#include "YINDetector.h"
#include <cmath>
#include <algorithm>

YINDetector::YINDetector(size_t maxWindowSize)
    : diff_(maxWindowSize / 2 + 1, 0.0f),
      cmndf_(maxWindowSize / 2 + 1, 0.0f) {}

void YINDetector::computeDifference(std::span<const float> samples, size_t maxTau) {
    std::fill(diff_.begin(), diff_.end(), 0.0f);

    const size_t N = samples.size();
    for (size_t tau = 1; tau <= maxTau; ++tau) {
        float sum = 0.0f;
        for (size_t i = 0; i + tau < N; ++i) {
            float d = samples[i] - samples[i + tau];
            sum += d * d;
        }
        diff_[tau] = sum;
    }
}

void YINDetector::computeCMNDF(size_t maxTau) {
    cmndf_[0] = 1.0f;
    float runningSum = 0.0f;

    for (size_t tau = 1; tau <= maxTau; ++tau) {
        runningSum += diff_[tau];
        if (runningSum > 0.0f) {
            cmndf_[tau] = diff_[tau] * static_cast<float>(tau) / runningSum;
        } else {
            cmndf_[tau] = 1.0f;
        }
    }
}

PitchResult YINDetector::process(std::span<const float> samples, int sampleRate) {
    PitchResult result{};

    if (samples.size() < 32) {
        return result;
    }

    const size_t maxTau = samples.size() / 2;
    computeDifference(samples, maxTau);
    computeCMNDF(maxTau);

    size_t bestTau = 0;
    for (size_t tau = 2; tau < maxTau; ++tau) {
        if (cmndf_[tau] < threshold_) {
            while (tau + 1 < maxTau && cmndf_[tau + 1] < cmndf_[tau]) {
                ++tau;
            }
            bestTau = tau;
            break;
        }
    }

    if (bestTau == 0) {
        auto it = std::min_element(cmndf_.begin() + 2, cmndf_.begin() + maxTau);
        bestTau = static_cast<size_t>(std::distance(cmndf_.begin(), it));
    }

    if (bestTau > 0) {
        result.frequencyHz = static_cast<float>(sampleRate) / static_cast<float>(bestTau);
        result.confidence = 1.0f - std::clamp(cmndf_[bestTau], 0.0f, 1.0f);
        result.voiced = result.confidence > 0.85f;
    }

    return result;
}