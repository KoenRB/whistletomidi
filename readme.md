# Whistle to MIDI tool

I'll be using the development of this application to explore some sound processing as well as working on some C++, compiling the project using CMake. The goal is to convert real-time whistling into MIDI input that can be used in DAWs or other music software.

---

## Usage

1. Build the project (see prerequisites below)
2. Run the executable:
   ```bash
   ./whistle_to_midi
   ```
3. Start whistling into your microphone
4. The application will:
   - print detected frequency and confidence in the terminal
   - send MIDI note on/off events to the default MIDI output (or a virtual port)

You can connect the output to a DAW (e.g. via a virtual MIDI device) to control instruments in real time.

---

## Prerequisites

### System dependencies (Linux)

```bash
sudo apt update
sudo apt install libasound2-dev libjack-jackd2-dev
```

---

### Build steps

```bash
git clone <your-repo-url>
cd whistle_to_midi

git submodule update --init --recursive

mkdir build
cd build
cmake ..
make -j
```

---

### Runtime requirements

- A working microphone
- A MIDI-compatible target (DAW, synth, or virtual MIDI port)

---

## Notes

- The current implementation is **monophonic** (one note at a time)
- Pitch detection is based on a **YIN-style algorithm**
- Performance and accuracy depend on:
  - microphone quality
  - background noise
  - stability of the whistle

This project is primarily exploratory and will likely evolve with:
- better smoothing / note tracking
- pitch bend support
- improved robustness to noise

---

## Disclaimer

This project was developed with the assistance of ChatGPT (OpenAI), which was used for code scaffolding, debugging, and exploring signal processing concepts.