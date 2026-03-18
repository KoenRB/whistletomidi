#pragma once
#include <memory>
#include <vector>
#include <RtMidi.h>

class MidiOutput {
public:
    MidiOutput();
    ~MidiOutput();

    void noteOn(int note, int velocity = 100, int channel = 0);
    void noteOff(int note, int velocity = 0, int channel = 0);

private:
    std::unique_ptr<RtMidiOut> midi_;
    void send(const std::vector<unsigned char>& msg);
};