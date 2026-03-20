#include "AppState.h"
#include "AudioEngine.h"
#include "MidiOutput.h"
#include "NoteTracker.h"
#include "YINDetector.h"
#ifdef WHISTLE_TO_MIDI_ENABLE_GUI
#include "GuiWindow.h"
#endif

#include <chrono>
#include <csignal>
#include <deque>
#include <iostream>
#include <thread>
#include <vector>


namespace {
AppState* gAppState = nullptr;

void onSignal(int) {
    if (gAppState) {
        gAppState->running.store(false);
    }
}
} // namespace

int main() {
    constexpr unsigned int sampleRate = 48000;
    constexpr unsigned int bufferFrames = 256;
    constexpr size_t analysisWindow = 1024;

    AudioEngine audio;
    YINDetector detector(analysisWindow);
    NoteTracker tracker;
    MidiOutput midi;
    AppState appState;
    gAppState = &appState;
    std::signal(SIGINT, onSignal);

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

            if (fifo.size() < analysisWindow) {
                return;
            }

            std::vector<float> window(fifo.begin(), fifo.end());

            auto pitch = detector.process(window, sampleRate);
            auto event = tracker.update(pitch);

            appState.voiced.store(pitch.voiced);
            appState.frequencyHz.store(pitch.frequencyHz);
            appState.confidence.store(pitch.confidence);

            if (pitch.voiced) {
                std::cout << "\rHz: " << pitch.frequencyHz
                          << " conf: " << pitch.confidence << "      " << std::flush;
            }

            switch (event.type) {
                case NoteEvent::Type::NoteOn:
                    midi.noteOn(event.midiNote);
                    appState.activeMidiNote.store(event.midiNote);
                    std::cout << "\nNote On: " << event.midiNote << "\n";
                    break;
                case NoteEvent::Type::NoteOff:
                    midi.noteOff(event.midiNote);
                    appState.activeMidiNote.store(-1);
                    std::cout << "\nNote Off: " << event.midiNote << "\n";
                    break;
                default:
                    break;
            }
        }
    );

#ifdef WHISTLE_TO_MIDI_ENABLE_GUI
    std::cout << "Listening... close the GUI window to quit.\n";
    GuiWindow gui(appState);
    gui.run();
#else
    std::cout << "Listening... press Ctrl+C to quit (GUI disabled).\n";
    while (appState.running.load()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
#endif

    appState.running.store(false);
    audio.stop();
    return 0;
}
