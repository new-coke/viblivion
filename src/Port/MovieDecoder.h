// Movie playback on FFmpeg: a worker decodes into a small BGRA frame queue; the clock follows audio; loops like Bink.
#ifndef PORT_MOVIEDECODER_H
#define PORT_MOVIEDECODER_H

#include <stdint.h>

// Audio output, called only from the decoder thread; deleted after that thread stops.
class MovieAudioSink
{
public:
    virtual ~MovieAudioSink() {}
    // Queues interleaved 16-bit frames; returns how many it took (fewer when its buffer is full).
    virtual uint32_t Write(const int16_t* apData, uint32_t auiFrames) = 0;
    // How many of the written frames have been played.
    virtual uint64_t Played() = 0;
    virtual void Play(bool abPlay) = 0;
};

// Returns null for no sound.
typedef MovieAudioSink* (*MovieSinkFactory)(void* apContext, uint32_t auiRate, uint32_t auiChannels);

struct MovieStats
{
    uint32_t uiDecoded;     // video frames decoded
    uint32_t uiShown;       // frames handed out for display
    uint32_t uiDropped;     // frames late at decode or display
    uint64_t uiAudioFrames; // audio sample frames queued to the sink
    uint64_t uiAudioPlayed; // of those, played
    double fClock;          // seconds on the movie clock
    double fMaxLag;         // worst lag of a shown frame behind the clock, seconds
};

class MovieDecoder
{
public:
    // Null if the file is missing or has no decodable video.
    static MovieDecoder* Open(const char* apPath, MovieSinkFactory apSinkFactory, void* apSinkContext);
    ~MovieDecoder();

    uint32_t Width() const;
    uint32_t Height() const;
    uint32_t Frames() const;        // frame count in the header
    uint32_t RateNum() const;
    uint32_t RateDen() const;
    uint32_t AudioRate() const;     // 0 without sound
    uint32_t AudioChannels() const;

    void Start();                   // waits for frame 0 (or EOF/quit), then starts the clock and sound; later calls do nothing
    bool FrameReady();              // a decoded frame is queued, or decoding has stopped
    bool FrameDue();                // FrameReady and the clock has reached the frame
    bool Advance();                 // makes the next queued frame current; false if none
    // The current frame's BGRA pixels, or null if it was dropped or there is none.
    const uint8_t* Pixels(uint32_t* apPitch);
    void Pause(bool abPause);
    MovieStats Stats();

    struct Impl;
private:
    MovieDecoder(Impl* apImpl) : pImpl(apImpl) {}
    Impl* pImpl;
};

#endif
