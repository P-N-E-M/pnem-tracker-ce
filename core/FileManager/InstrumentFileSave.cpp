// PNEM CE: Build kit (see InstrumentFileSave.h).

#include "InstrumentFileSave.h"

#include "VoiceStreamManager.h"
#include "fileManager.h"
#include "fileManagerDefs.h"
#include "fileTransfer.h"

#include <cstdio>
#include <cstring>
#include <strings.h>

namespace
{
// The silence between the parts of a kit
const uint8_t kSilence[4096] = {};
constexpr uint32_t kMaxGapFrames = sizeof(kSilence) / sizeof(int16_t);
constexpr uint32_t kMinGapFrames = 8;

const char* withoutRoot(const char* path)
{
    return path[0] == '/' ? path + 1 : path;
}
} // namespace

// The file being written is a file an instrument streams from (FAT doesn't mind case)
bool InstrumentFileSave::isOwnSource(const char* path) const
{
    return strcasecmp(withoutRoot(path), withoutRoot(destPath)) == 0;
}

// The instrument named after the file (without .pti): the Sample Loader names what it loads so
void InstrumentFileSave::nameAfterFile(strInstrument& instrument) const
{
    const char* slash = strrchr(destPath, '/');
    const char* base = slash != nullptr ? slash + 1 : destPath;
    size_t nameLen = strlen(base);
    if (nameLen > 4 && strcasecmp(base + nameLen - 4, ".pti") == 0)
    {
        nameLen -= 4;
    }
    if (nameLen > sizeof(instrument.sample.file_name) - 1)
    {
        nameLen = sizeof(instrument.sample.file_name) - 1;
    }
    memcpy(instrument.sample.file_name, base, nameLen);
    instrument.sample.file_name[nameLen] = 0;
}

bool InstrumentFileSave::startKit(int first, int last, const char* path)
{
    if (newFileManager.getStatus() != fmIdle || newFileManager.getCurrentOperation() != fmNoOperation)
    {
        return false;
    }
    if (first < 0 || last >= kSampleInstrumentsCount || first > last || strlen(path) >= sizeof(destPath))
    {
        return false;
    }
    strcpy(destPath, path);

    // The parts: each active instrument's sample from its start point to its end point
    partCount = 0;
    stereoOut = false;
    uint32_t sum = 0;
    for (int i = first; i <= last; i++)
    {
        const strInstrument& instrument = mtProject.instrument[i];
        if (!instrument.isActive)
        {
            continue;
        }
        const strSampleMemory& memory = mtProject.sampleMemory[i];
        const uint32_t frames = instrument.sample.length;
        if (partCount >= kMaxParts || frames == 0)
        {
            return false;
        }
        Part& part = parts[partCount++];
        part.slot = (uint8_t)i;
        part.streamed = memory.isStreamed;
        part.stereo = newFileManager.isInstrumentStereo(i);
        if (part.streamed)
        {
            const char* stream = voiceStreamManager.getInstrumentStreamPath(i);
            if (stream == nullptr || stream[0] == 0 || isOwnSource(stream) || !fileSystem->exists(stream) ||
                fileSystem->getFileSize(stream) <
                  memory.fileDataOffset + frames * sizeof(int16_t) * (part.stereo ? 2 : 1))
            {
                return false; // no file, the kit's own path, or less in it than the instrument says
            }
        }
        else if (memory.address[strSampleMemory::kLeft] == nullptr ||
                 (part.stereo && memory.address[strSampleMemory::kRight] == nullptr))
        {
            return false;
        }
        uint32_t from = (uint32_t)((uint64_t)instrument.startPoint * frames / MAX_16BIT);
        uint32_t to = (uint32_t)((uint64_t)instrument.endPoint * frames / MAX_16BIT);
        if (to > frames)
        {
            to = frames;
        }
        if (to <= from)
        {
            from = 0;
            to = frames;
        }
        part.firstFrame = from;
        part.frames = to - from;
        stereoOut = stereoOut || part.stereo;
        sum += part.frames;
    }
    if (partCount < 2)
    {
        return false;
    }

    // The silence between the parts: two slice point steps, and a little
    uint32_t gap = kMinGapFrames;
    for (int i = 0; i < 3; i++)
    {
        const uint32_t total = sum + gap * (partCount - 1);
        gap = 2 * ((total + MAX_16BIT - 1) / MAX_16BIT) + kMinGapFrames;
    }
    if (gap > kMaxGapFrames)
    {
        return false; // a kit of half an hour and more
    }
    gapFrames = gap;
    const uint32_t total = sum + gap * (partCount - 1);

    // A Beat Slice instrument with the default settings, a slice in the middle of each silence
    strInstrument instrument;
    newFileManager.setDefaultActiveInstrument(&instrument);
    instrument.sample.type = mtSampleTypeWaveFile;
    instrument.sample.length = total;
    instrument.playMode = playModeBeatSlice;
    instrument.sliceNumber = partCount;
    instrument.selectedSlice = 0;
    uint32_t partStart = 0;
    for (uint8_t k = 0; k < partCount; k++)
    {
        const uint32_t at = k == 0 ? 0 : partStart - gap / 2;
        instrument.slices[k] = (uint16_t)(((uint64_t)at * MAX_16BIT + total / 2) / total);
        partStart += parts[k].frames + gap;
    }
    nameAfterFile(instrument);
    newFileManager.writeInstrumentToFileStruct(&instrument, &header);

    const uint8_t channels = stereoOut ? 2 : 1;
    begin(channels * (2 * partCount - 1), total * sizeof(int16_t) * channels);
    return true;
}

void InstrumentFileSave::begin(uint16_t pieces, uint32_t bytes)
{
    // A file that is there already was confirmed by the user: start from an empty one
    if (fileSystem->exists(destPath))
    {
        fileSystem->remove(destPath);
    }
    pieceCount = pieces;
    piece = 0;
    pieceStarted = false;
    totalBytes = bytes;
    destOffset = sizeof(strInstrumentFile);
    fileTransfer.clearBytesComplited();
    step = Step::header;
    newFileManager.setStatus(fmSavingInstrumentToFile);
    newFileManager.setCurrentOperation(fmSaveInstrumentToFile);
}

// The next piece, per channel: a part (a mono one's data in both channels) or the silence after it
bool InstrumentFileSave::startPiece()
{
    const uint16_t perChannel = 2 * partCount - 1;
    const uint16_t channel = piece / perChannel;
    const uint16_t inChannel = piece % perChannel;
    if (inChannel % 2 == 1)
    {
        pieceSource = Source::silence;
        pieceBytes = gapFrames * sizeof(int16_t);
        return true;
    }
    const Part& part = parts[inChannel / 2];
    const strSampleMemory& memory = mtProject.sampleMemory[part.slot];
    const bool right = channel == 1 && part.stereo;
    pieceBytes = part.frames * sizeof(int16_t);
    if (part.streamed)
    {
        const char* stream = voiceStreamManager.getInstrumentStreamPath(part.slot);
        if (stream == nullptr || strlen(stream) >= sizeof(sourcePath))
        {
            return false;
        }
        strcpy(sourcePath, stream);
        pieceSource = Source::file;
        pieceSourceOffset = memory.fileDataOffset +
                            (right ? mtProject.instrument[part.slot].sample.length * sizeof(int16_t) : 0) +
                            part.firstFrame * sizeof(int16_t);
        return true;
    }
    const int16_t* data = memory.address[right ? strSampleMemory::kRight : strSampleMemory::kLeft];
    if (data == nullptr)
    {
        return false;
    }
    pieceSource = Source::memory;
    pieceMemory = reinterpret_cast<const uint8_t*>(data + part.firstFrame);
    return true;
}

void InstrumentFileSave::update()
{
    switch (step)
    {
        case Step::header:
        {
            uint32_t written = 0;
            const uint8_t status = fileTransfer.saveInstrumentStructToInstrumentFile(
              (uint8_t*)&header, sizeof(header), destPath, &written);
            if (status == fileTransferEnd)
            {
                step = Step::pieces;
            }
            else if (status >= fileTransferError)
            {
                fail();
            }
            break;
        }
        case Step::pieces:
        {
            if (!pieceStarted)
            {
                if (!startPiece())
                {
                    fail();
                    break;
                }
                pieceStarted = true;
            }
            uint8_t status;
            switch (pieceSource)
            {
                case Source::silence:
                    status = fileTransfer.saveSampleRawDataToFile(
                      const_cast<uint8_t*>(kSilence), pieceBytes, destPath, destOffset);
                    break;
                case Source::memory:
                    status = fileTransfer.saveSampleRawDataToFile(
                      const_cast<uint8_t*>(pieceMemory), pieceBytes, destPath, destOffset);
                    break;
                default:
                    status = fileTransfer.copyRawDataBetweenFiles(
                      sourcePath, pieceSourceOffset, destPath, destOffset, pieceBytes);
                    break;
            }
            if (status == fileTransferEnd)
            {
                destOffset += pieceBytes;
                pieceStarted = false;
                if (++piece >= pieceCount)
                {
                    step = Step::finish;
                }
            }
            else if (status >= fileTransferError)
            {
                fail();
            }
            break;
        }
        case Step::finish:
        {
            newFileManager.setStatus(fmSaveInstrumentEnd);
            newFileManager.setCurrentOperation(fmNoOperation);
            break;
        }
    }
}

float InstrumentFileSave::getProgress()
{
    if (step == Step::header || totalBytes == 0)
    {
        return 0.0f;
    }
    if (step == Step::finish)
    {
        return 1.0f;
    }
    const uint32_t done = fileTransfer.getBytesComplited();
    return done >= totalBytes ? 1.0f : (float)done / totalBytes;
}

void InstrumentFileSave::fail()
{
    fileSystem->remove(destPath); // no half file left behind
    // Not stopOperationWithError: that restarts the audio engine (clearing reverb and delay) for
    // operations that stop it, and this one leaves it running
    newFileManager.setStatus(fmSaveInstrumentError);
    newFileManager.resetCurrentOperationStep();
    newFileManager.setCurrentOperation(fmNoOperation);
}
