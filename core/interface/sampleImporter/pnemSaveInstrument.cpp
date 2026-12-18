// PNEM CE: Save instrument and Build kit in the Sample Loader.
//
// The button that said Delete unused now says More (with two dots, as in Sample Playback's Slice): it
// toggles a second row of buttons, Delete unused, Save instrument and Build kit, while the lists above
// work as before.
//
// Save instrument saves the instrument selected in the list as a .pti file, with its sample and all
// its settings, as CE's own Save .pti on the Instrument Effects screen does (the same file browser and
// the same remembered folder). The Sample Loader loads such a file back with all its settings, under
// that name.
//
// Build kit, next to it, does the same for a run of instruments selected in the list (Shift + Up or
// Down): one Beat Slice instrument with a slice per instrument (see InstrumentFileSave.h).

#include "sampleImporter/sampleImporter.h"

#include "core/interfacePopups.h"
#include "fileBrowser/GlobalFileBrowser.h"
#include "fileManager.h"
#include "mtSequencer.h"
#include "util_string.h"

#include <string>

namespace
{
cSampleImporter* const SI = &sampleImporter;

// The folder CE's Save .pti remembers, so both go to the same one
constexpr const char kContextKey[] = "save_pti";

void openBrowser(const char* title, const std::string& defaultName, uint8_t slot,
                 std::function<void(const std::string&)> onConfirm)
{
    SI->stopPlayingAll();
    sequencer.stopManualNotes();

    GlobalFileBrowserConfig cfg;
    cfg.mode = GlobalFileBrowserConfig::Mode::kSaveGenericFile;
    cfg.title = title;
    cfg.initialDirectory = "/";
    cfg.defaultFileName = defaultName;
    cfg.extensionFilter = ".pti";
    cfg.maxNameLength = sizeof(strInstrument::strSampleBankSlot::file_name) - 1;
    cfg.contextKey = kContextKey;
    cfg.returnModule = SI;
    cfg.returnModuleOptions = slot + 1; // the Sample Loader opens on that instrument
    cfg.onConfirm = std::move(onConfirm);
    openGlobalFileBrowser(cfg);
}

// The instrument's name without .pti
std::string nameOf(uint8_t slot)
{
    std::string name = mtProject.instrument[slot].sample.file_name;
    if (name.empty())
    {
        name = "instrument";
    }
    else if (name.size() > 4 && hasFileExtension(name.c_str(), "pti"))
    {
        name.resize(name.size() - 4);
    }
    return name;
}
} // namespace

//------------------------------------------------------------------------------------------------

void cSampleImporter::pnemShowRow()
{
    pnemLabelDataMore.dotIndicator.count = 2;
    pnemLabelDataMore.dotIndicator.current = pnemMorePage ? 1 : 0;
    display.setControlData(label[5], &pnemLabelDataMore);
    display.setAddControlStyle(label[5], controlStyleSpecialFx2);
    display.setControlColors(label[5], display.getTheme().moreButtonColors);
    display.refreshControl(label[5]);

    if (!pnemMorePage)
    {
        return;
    }
    display.setControlText(label[0], "Delete");
    display.setControlText2(label[0], "unused");
    display.setControlText(label[1], "Save");
    display.setControlText2(label[1], "instrument");
    display.setControlText(label[2], "Build");
    display.setControlText2(label[2], "kit");
    for (uint8_t i = 3; i < 5; i++)
    {
        display.setControlText(label[i], "");
        display.setControlText2(label[i], "");
    }
    for (uint8_t i = 0; i < 3; i++)
    {
        display.setControlValue(label[i], 1); // two lines
        display.setControlStyle2(label[i], controlStyleCenterX | controlStyleCenterY | controlStyleFont3);
    }
    pnemRow2Colors();
}

void cSampleImporter::pnemRow2Colors()
{
    // As Delete unused and Rename were: with the instrument list selected (Save: a sample in the slot)
    const uint32_t* active = display.getTheme().activeButtonLabelsColors;
    const uint32_t* inactive = display.getTheme().inactiveButtonLabelsColors;
    display.setControlColors(label[0], selectedPlace == 1 ? active : inactive);
    display.setControlColors(label[1],
                             selectedPlace == 1 && mtProject.instrument[selectedSlot].isActive == 1
                               ? active
                               : inactive);
    display.setControlColors(label[2], pnemKitSelected() ? active : inactive);
    for (uint8_t i = 0; i < 5; i++)
    {
        display.refreshControl(label[i]);
    }
}

// Build kit: two or more instruments with a sample selected in the instrument list
bool cSampleImporter::pnemKitSelected()
{
    if (selectedPlace != 1 || selectionLength[listInstruments] < 2)
    {
        return false;
    }
    uint8_t count = 0;
    for (int i = getSelectionStart(listInstruments); i <= getSelectionEnd(listInstruments); i++)
    {
        if (i >= 0 && i < kSampleInstrumentsCount && mtProject.instrument[i].isActive)
        {
            count++;
        }
    }
    return count >= 2;
}

void cSampleImporter::pnemBuildKit()
{
    if (!pnemKitSelected())
    {
        return;
    }
    const uint8_t first = getSelectionStart(listInstruments);
    const uint8_t last = getSelectionEnd(listInstruments);
    openBrowser("Build Kit (.pti)", "Kit", first,
                [first, last](const std::string& path)
                {
                    sequencer.stopManualNotes();
                    if (newFileManager.saveKitToFile(first, last, path.c_str()))
                    {
                        SI->ip->blockAllInputs(); // until pnemSaveStatus sees the end
                    }
                    else
                    {
                        mtPopups.show(1, "This kit can't be built here.");
                    }
                });
}

void cSampleImporter::pnemSaveInstrument()
{
    const uint8_t slot = selectedSlot;
    if (selectedPlace != 1 || slot >= kSampleInstrumentsCount ||
        mtProject.instrument[slot].isActive != 1 || mtProject.instrument[slot].sample.length == 0)
    {
        return;
    }
    openBrowser("Save Instrument (.pti)", nameOf(slot), slot,
                [slot](const std::string& path)
                {
                    sequencer.stopManualNotes();
                    const bool ok = newFileManager.saveInstrumentToPtiFile(slot, path.c_str());
                    mtPopups.show(ok ? 0 : 1, ok ? "Instrument saved" : "Error saving .pti");
                    SI->refreshExplorerList(true); // the folder on the left may be the one it went to
                });
}

bool cSampleImporter::pnemSaveStatus(uint8_t status)
{
    if (status != fmSaveInstrumentEnd && status != fmSaveInstrumentError)
    {
        return false;
    }
    newFileManager.clearStatus();
    ip->unblockAllInputs();
    if (status == fmSaveInstrumentEnd)
    {
        mtPopups.show(0, "Kit saved");
        refreshExplorerList(true); // the folder on the left may be the one it went to
    }
    else
    {
        mtPopups.show(1, "Building the kit failed");
    }
    return true;
}
