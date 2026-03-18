#pragma once
#include <cmath>
#include <optional>

inline std::optional<int> hzToMidi(float hz) {
    if (hz <= 0.0f) return std::nullopt;
    int midi = static_cast<int>(std::lround(69.0 + 12.0 * std::log2(hz / 440.0f)));
    if (midi < 0 || midi > 127) return std::nullopt;
    return midi;
}

inline float midiToHz(int midi) {
    return 440.0f * std::pow(2.0f, (midi - 69) / 12.0f);
}

inline float centsOff(float hz, int midi) {
    float ref = midiToHz(midi);
    return 1200.0f * std::log2(hz / ref);
}