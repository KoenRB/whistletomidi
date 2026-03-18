#pragma once
#include <functional>
#include <memory>
#include <vector>
#include <RtAudio.h>

class AudioEngine {
public:
    using Callback = std::function<void(const float*, unsigned int)>;

    AudioEngine();
    ~AudioEngine();

    void start(unsigned int sampleRate, unsigned int bufferFrames, Callback cb);
    void stop();

private:
    std::unique_ptr<rt::audio::RtAudio> audio_;
    Callback callback_;

    static int rtCallback(void* outputBuffer,
                          void* inputBuffer,
                          unsigned int nBufferFrames,
                          double streamTime,
                          RtAudioStreamStatus status,
                          void* userData);
};