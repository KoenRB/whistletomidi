#pragma once
#include "PitchDetector.h"
#include <optional>

struct NoteEvent {
    enum class Type { None, NoteOn, NoteOff, PitchUpdate };
    Type type = Type::None;
    int midiNote = 0;
    int velocity = 100;
};

class NoteTracker {
public:
    NoteEvent update(const PitchResult& pitch);

private:
    std::optional<int> activeNote_;
    std::optional<int> candidateNote_;
    int candidateFrames_ = 0;
    int silenceFrames_ = 0;

    static constexpr int kRequiredStableFrames = 3;
    static constexpr int kRequiredSilenceFrames = 4;
};