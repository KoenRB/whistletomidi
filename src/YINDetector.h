#pragma once
#include "PitchDetector.h"
#include <vector>

class YINDetector : public PitchDetector {
public:
    explicit YINDetector(size_t maxWindowSize);

    PitchResult process(std::span<const float> samples, int sampleRate) override;

private:
    std::vector<float> diff_;
    std::vector<float> cmndf_;

    float threshold_ = 0.12f;

    void computeDifference(std::span<const float> samples, size_t maxTau);
    void computeCMNDF(size_t maxTau);
};