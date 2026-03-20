#pragma once

#include <atomic>

struct AppState {
    std::atomic<bool> running{true};
    std::atomic<bool> voiced{false};
    std::atomic<float> frequencyHz{0.0f};
    std::atomic<float> confidence{0.0f};
    std::atomic<int> activeMidiNote{-1};
};
