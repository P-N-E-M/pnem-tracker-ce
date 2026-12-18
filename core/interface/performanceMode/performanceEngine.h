
#ifndef INTERFACE_PERFORMANCEMODE_PERFORMANCEENGINE_H_
#define INTERFACE_PERFORMANCEMODE_PERFORMANCEENGINE_H_

#include "mtStructs.h"
#include <stdint.h>

struct strPerformDataSource
{
    uint16_t* tracksPatterns; //	uint16_t perfTracksPatterns[8]  = {1,1,1,1,1,1,1,1};
    uint8_t* fxInSlot;        //	uint8_t perfFxPlaces[12] 		= {1,2,3,4,5,6,7,8,9,10,11,12}; // jakie
                              // efekty w 12 slotach
    int16_t* valuesInSlot;    //	int16_t perfFxValues[12][4] 	=
                              //{{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}};
    uint8_t* selectedValueInSlot; //	uint8_t perfSelectedValues[12] 	= {0,0,0,0,0,0,0,0,0,0,0,0};
    uint8_t* trackState; //	uint8_t perfTracksState[8] = {0,0,0,0,0,0,0,0}; // narazie nie uzywana
    void (*saveFunct)(void);
    void (*forceSaveFunct)(void);
    int16_t* ccValues;
    uint8_t* isCcSelected;
};

class cPerformFx;

class cPerformEngine
{
  public:
    cPerformEngine(uint8_t fx_count,
                   strPerformDataSource source[],
                   const uint8_t data_sources_count)
      : fxCount(fx_count)
      , fxList(
          new cPerformFx*[fx_count]) /*, dataSource(new strPerformDataSource*[data_sources_count])*/
    {
        dataSources = source;
        dataSourcesCount = data_sources_count;
        readPerfData(0);
    }

    ~cPerformEngine() {}

    bool turnOff();

    void forceSaveConfig();

    void setEditState(uint8_t state) { editState = (state ? true : false); }
    void changeSlotFx(uint8_t slot, int8_t change);

    void swapSlotFx(uint8_t slotFrom, uint8_t slotTo);
    void copySlotFx(uint8_t slot);
    void pasteSlotFx(uint8_t slot);

    void loadSelectedValuesToTempValues();

    const uint8_t getFxCount() { return fxCount; }
    const char* getSlotFxName(uint8_t slot);
    int8_t getSelectedRow(uint8_t slot);
    uint8_t getTrackState(uint8_t track);
    uint8_t slotChanged(uint8_t slot);

    void fillSlotFxValue(uint8_t slot, uint8_t row, char* value);

    void resetSelectedRows();
    void setSelectedRow(uint8_t slot, uint8_t row);
    void setSlotState(uint8_t slot, uint8_t state);

    void setTrackState(uint8_t track, uint8_t state);
    void toggleTrackState(uint8_t track);
    void disarmHiddenTracks(uint8_t maxTracks);

    void resetAllFx();
    void resetFxOnTrack(uint8_t fx, uint8_t track);
    void resetSlotFx(uint8_t slot);
    void loadAllSlotsFxOnTrack(uint8_t track);
    void loadFxValuesOnTrack(uint8_t slot, uint8_t track);

    void loadGlobalFxValue(int fxIdx, int value);
    void resetGlobalFxValue(int fxIdx);

    void loadSlotFxValues(uint8_t slot);
    void loadCCValuesOnAffectedTracks(uint8_t slot);
    void resetOtherSlotsWithSameFx(uint8_t slot);
    void resetSlotsWithBlockedFx(uint8_t slot);

    void changeSlotFxValue(uint8_t slot, int16_t value);

    void readPerfData(uint8_t source_index)
    {
        if (source_index >= dataSourcesCount)
            return;

        slotToFx = dataSources[source_index].fxInSlot;
        slotToRow = dataSources[source_index].selectedValueInSlot;
        slotRowToValue = dataSources[source_index].valuesInSlot;
        sourceDataSaveFunct = dataSources[source_index].saveFunct;
        sourceDataForceSaveFunct = dataSources[source_index].forceSaveFunct;
        slotToActiveCC = dataSources[source_index].isCcSelected;
        slotToCCValue = dataSources[source_index].ccValues;
        slotExtraBits = dataSources[source_index].trackState; // PNEM: Performance scenes
        sceneEditSlot = -1;

        // wymuszenie poprawnosci danych wejsciowych
        for (uint8_t slot = 0; slot < 12; slot++)
        {
            if (slotToFx[slot] >= fxCount)
                slotToFx[slot] = 0;
            if (slotToRow[slot] >= 4)
                slotToRow[slot] = 0;
            // if(*(slotRowToValue+) >= 4) slotRowToValue[slot] = 0; // value niech se bedzie jakie
            // chce
        }
    }

    // CC mode
    void setCCValue(uint8_t value, uint8_t slot);
    void setCCMode(uint8_t slot);
    void clearCCMode(uint8_t slot);
    void clearCC(uint8_t slot);

    // PNEM: Performance scenes. A column of the scene type turns its pads into Off and three
    // scenes; a scene holds a position (0: the top pad, off; 1..3) for every other column.
    // Stored without a new field: 3 scenes x 11 other columns x 2 bits = 66 bits, in the scene
    // column's own four values (64 bits) and 2 bits of the unused trackState data per column.
    bool isSceneSlot(uint8_t slot) const;
    void scenePadPressed(uint8_t slot, uint8_t row); // after CE's own pad press
    void scenePadReleased(uint8_t slot);             // after CE's own pad release
    void otherPadPressed(uint8_t slot);              // a press on another column (Rec stores)

    // PNEM: the top row's own value of the column with this type (fxSetup::topRowIsValue), 0 if
    // none has that type
    int16_t topRowValue(uint8_t fxId) const;
    bool topRowIsValue(uint8_t slot) const;
    bool fxTopRowIsValue(uint8_t fxId) const; // the type's top row has a value (kept on load)
    void sceneEditBegin();                           // Rec on: the scene playing is edited
    void sceneEditEnd();                             // Rec off
    uint8_t sceneEditNumber() const;                 // 1..3 while a scene is edited, else 0

  private:
    // PNEM: Performance scenes
    struct SceneCopy
    {
        uint8_t position[3][12];
    };
    uint8_t* slotExtraBits = nullptr;
    int8_t sceneEditSlot = -1;
    uint8_t sceneEditIdx = 0;
    bool sceneHeld[12] = {};
    bool isSceneEligible(uint8_t sceneSlot, uint8_t column) const;
    uint8_t scenePosition(uint8_t sceneSlot, uint8_t scene, uint8_t column) const;
    void setScenePosition(uint8_t sceneSlot, uint8_t scene, uint8_t column, uint8_t position);
    void readScenes(uint8_t slot, SceneCopy& copy) const;
    void writeScenes(uint8_t slot, const SceneCopy& copy);
    void clearSceneBits(uint8_t slot);
    void applyScene(uint8_t sceneSlot, uint8_t row);
    void storeScene(uint8_t sceneSlot, uint8_t scene);
    void setSlotRowNow(uint8_t slot, uint8_t row);

    friend cPerformFx;

    const uint8_t fxCount;
    cPerformFx** fxList;
    strPerformDataSource* dataSources;
    uint8_t dataSourcesCount;

    bool editState;
    bool isSlotCopied = false;
    uint8_t slotCopied;

    bool afectedTrack[kMaxAllTracksInTrackers];

    uint8_t* slotToFx;
    uint8_t* slotToRow;
    int16_t* slotRowToValue;
    void (*sourceDataSaveFunct)(void);
    void (*sourceDataForceSaveFunct)(void);
    uint8_t* slotToActiveCC;
    int16_t* slotToCCValue;

    uint8_t tracksPerformanceState[kMaxAllTracksInTrackers] = { 0 }; // afektowane tracki

    int16_t slotsTempValues[12] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    }; // tymczasowe zmieniane bez reca
    uint8_t slotsState[12] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    }; // czy slot jest aktywny (pad wcisniety)

    // do odpytywania przez interfejs w celu odwieznia na ekranie
    uint8_t slotChangeFlag[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    ;
};

extern cPerformEngine performance;

extern const uint8_t performanceDataSourceCount;
extern const uint8_t performanceSceneFxId; // PNEM: Performance scenes: the scene column's type
extern strPerformDataSource performanceDataSource[];

#endif /* INTERFACE_PERFORMANCEMODE_PERFORMANCEENGINE_H_ */
