#include "AudioEngine.h"
#include <stdexcept>

AudioEngine::AudioEngine()
    : audio_(std::make_unique<rt::audio::RtAudio>()) {}

AudioEngine::~AudioEngine() {
    stop();
}

int AudioEngine::rtCallback(void*,
                            void* inputBuffer,
                            unsigned int nBufferFrames,
                            double,
                            RtAudioStreamStatus,
                            void* userData) {
    auto* self = static_cast<AudioEngine*>(userData);
    if (!inputBuffer || !self->callback_) return 0;

    auto* in = static_cast<float*>(inputBuffer);
    self->callback_(in, nBufferFrames);
    return 0;
}

void AudioEngine::start(unsigned int sampleRate, unsigned int bufferFrames, Callback cb) {
    callback_ = std::move(cb);

    rt::audio::RtAudio::StreamParameters inputParams;
    inputParams.deviceId = audio_->getDefaultInputDevice();
    inputParams.nChannels = 1;
    inputParams.firstChannel = 0;

    audio_->openStream(
        nullptr,
        &inputParams,
        RTAUDIO_FLOAT32,
        sampleRate,
        &bufferFrames,
        &AudioEngine::rtCallback,
        this
    );

    audio_->startStream();
}

void AudioEngine::stop() {
    if (audio_ && audio_->isStreamRunning()) {
        audio_->stopStream();
    }
    if (audio_ && audio_->isStreamOpen()) {
        audio_->closeStream();
    }
}