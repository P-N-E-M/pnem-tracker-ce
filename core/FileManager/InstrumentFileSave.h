// PNEM CE: Build kit (Sample Loader > More).
//
// Build kit writes a run of instruments as one Beat Slice instrument: each instrument's sample from
// its start point to its end point, one after the other, with a slice at the start of each. Between
// two of them sits a little silence, wider than a slice point's step (a slice point is a 16-bit
// fraction of the whole sample), and the slice point lies in its middle: a slice never starts in the
// tail of the one before or cuts into an attack. Stereo if any of them is (a mono one in both
// channels); the kit has the default settings, in Beat Slice mode, and the file's name.
//
// The sample data comes from where CE 1.1 plays it from, as its own Save .pti does
// (cFileManager::saveInstrumentToPtiFile): from memory, or for a streamed instrument from the file
// it streams (its data at the instrument's fileDataOffset, the channels one after the other).
// Save instrument itself is CE's saveInstrumentToPtiFile.

#ifndef FILEMANAGER_INSTRUMENTFILESAVE_H_
#define FILEMANAGER_INSTRUMENTFILESAVE_H_

#include "FileManagerOperation.h"
#include "fileManagerDefs.h"

#include <stdint.h>

class InstrumentFileSave : public FileManagerOperation
{
  public:
    static constexpr uint8_t kMaxParts = MAX_SLICE_NUMBER;

    // Build kit: the active instruments from `first` to `last` (at least two, each with sample
    // data). Starts the operation (the file manager must be idle); false if it can't: fewer than
    // two, no sample data, the path too long, or the path is a file one of them streams from.
    bool startKit(int first, int last, const char* destPath);

    virtual void update() override;
    virtual float getProgress() override;

  private:
    enum class Step : uint8_t
    {
        header,
        pieces,
        finish,
    };

    enum class Source : uint8_t
    {
        silence,
        memory,
        file,
    };

    struct Part
    {
        uint8_t slot;
        bool stereo;
        bool streamed;       // data in the file it streams from, else in memory
        uint32_t firstFrame; // its start point
        uint32_t frames;     // to its end point
    };

    bool isOwnSource(const char* path) const;
    void nameAfterFile(strInstrument& instrument) const;
    void begin(uint16_t pieces, uint32_t bytes);
    bool startPiece();
    void fail();

    Step step = Step::header;

    uint8_t partCount = 0;
    Part parts[kMaxParts];
    bool stereoOut = false;
    uint32_t gapFrames = 0;

    // The pieces after the header: per channel, each part and the silence after it
    uint16_t piece = 0;
    uint16_t pieceCount = 0;
    bool pieceStarted = false;
    Source pieceSource = Source::silence;
    const uint8_t* pieceMemory = nullptr;
    uint32_t pieceSourceOffset = 0;
    uint32_t pieceBytes = 0;
    uint32_t destOffset = 0;
    uint32_t totalBytes = 0;

    char destPath[PATCH_SIZE];
    char sourcePath[PATCH_SIZE];
    strInstrumentFile header;
};

#endif /* FILEMANAGER_INSTRUMENTFILESAVE_H_ */
