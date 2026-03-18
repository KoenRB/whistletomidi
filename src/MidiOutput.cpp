#include "MidiOutput.h"

MidiOutput::MidiOutput()
    : midi_(std::make_unique<RtMidiOut>()) {
    if (midi_->getPortCount() > 0) {
        midi_->openPort(0);
    } else {
        midi_->openVirtualPort("WhistleToMidi");
    }
}

MidiOutput::~MidiOutput() = default;

void MidiOutput::send(const std::vector<unsigned char>& msg) {
    midi_->sendMessage(&msg);
}

void MidiOutput::noteOn(int note, int velocity, int channel) {
    send({
        static_cast<unsigned char>(0x90 | (channel & 0x0F)),
        static_cast<unsigned char>(note & 0x7F),
        static_cast<unsigned char>(velocity & 0x7F)
    });
}

void MidiOutput::noteOff(int note, int velocity, int channel) {
    send({
        static_cast<unsigned char>(0x80 | (channel & 0x0F)),
        static_cast<unsigned char>(note & 0x7F),
        static_cast<unsigned char>(velocity & 0x7F)
    });
}