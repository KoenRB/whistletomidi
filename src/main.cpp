#include "AudioEngine.h"
#include "YINDetector.h"
#include "NoteTracker.h"
#include "MidiOutput.h"
#include <deque>
#include <iostream>
#include <vector>

int main() {
    constexpr unsigned int sampleRate = 48000;
    constexpr unsigned int bufferFrames = 256;
    constexpr size_t analysisWindow = 1024;

    AudioEngine audio;
    YINDetector detector(analysisWindow);
    NoteTracker tracker;
    MidiOutput midi;

    std::deque<float> fifo;
    fifo.resize(analysisWindow, 0.0f);

    audio.start(sampleRate, bufferFrames,
        [&](const float* input, unsigned int nFrames) {
            for (unsigned int i = 0; i < nFrames; ++i) {
                fifo.push_back(input[i]);
                if (fifo.size() > analysisWindow) {
                    fifo.pop_front();
                }
            }

            if (fifo.size() < analysisWindow) return;

            std::vector<float> window(fifo.begin(), fifo.end());

            auto pitch = detector.process(window, sampleRate);
            auto event = tracker.update(pitch);

            if (pitch.voiced) {
                std::cout << "\rHz: " << pitch.frequencyHz
                          << " conf: " << pitch.confidence << "      " << std::flush;
            }

            switch (event.type) {
                case NoteEvent::Type::NoteOn:
                    midi.noteOn(event.midiNote);
                    std::cout << "\nNote On: " << event.midiNote << "\n";
                    break;
                case NoteEvent::Type::NoteOff:
                    midi.noteOff(event.midiNote);
                    std::cout << "\nNote Off: " << event.midiNote << "\n";
                    break;
                default:
                    break;
            }
        }
    );

    std::cout << "Listening... press Enter to quit.\n";
    std::cin.get();

    audio.stop();
    return 0;
}