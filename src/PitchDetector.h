#pragma once
#include <span>

struct PitchResult {
    float frequencyHz = 0.0f;
    float confidence = 0.0f;
    bool voiced = false;
};

class PitchDetector {
public:
    virtual ~PitchDetector() = default;
    virtual PitchResult process(std::span<const float> samples, int sampleRate) = 0;
};