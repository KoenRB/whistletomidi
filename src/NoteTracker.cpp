#include "NoteTracker.h"
#include "Utils.h"
#include <cmath>

NoteEvent NoteTracker::update(const PitchResult& pitch) {
    NoteEvent event{};

    if (!pitch.voiced) {
        candidateNote_.reset();
        candidateFrames_ = 0;
        silenceFrames_++;

        if (activeNote_ && silenceFrames_ >= kRequiredSilenceFrames) {
            event.type = NoteEvent::Type::NoteOff;
            event.midiNote = *activeNote_;
            activeNote_.reset();
        }
        return event;
    }

    silenceFrames_ = 0;

    auto midiOpt = hzToMidi(pitch.frequencyHz);
    if (!midiOpt) return event;

    int midi = *midiOpt;

    if (!candidateNote_ || *candidateNote_ != midi) {
        candidateNote_ = midi;
        candidateFrames_ = 1;
        return event;
    }

    candidateFrames_++;

    if (!activeNote_) {
        if (candidateFrames_ >= kRequiredStableFrames) {
            activeNote_ = midi;
            event.type = NoteEvent::Type::NoteOn;
            event.midiNote = midi;
        }
        return event;
    }

    if (*activeNote_ != midi && candidateFrames_ >= kRequiredStableFrames) {
        event.type = NoteEvent::Type::NoteOff;
        event.midiNote = *activeNote_;
        activeNote_ = midi;
        candidateFrames_ = 0;
        return event;
    }

    return event;
}