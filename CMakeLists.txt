cmake_minimum_required(VERSION 3.16)
project(whistle_to_midi)

set(CMAKE_CXX_STANDARD 20)

# RtAudio
add_library(rtaudio
    external/rtaudio/RtAudio.cpp
)
target_include_directories(rtaudio PUBLIC external/rtaudio)

# RtMidi
add_library(rtmidi
    external/rtmidi/RtMidi.cpp
)
target_include_directories(rtmidi PUBLIC external/rtmidi)

# Platform-specific audio backend
if (UNIX AND NOT APPLE)
    target_compile_definitions(rtaudio PRIVATE __LINUX_ALSA__)
    target_link_libraries(rtaudio PRIVATE asound pthread)

    target_compile_definitions(rtmidi PRIVATE __LINUX_ALSA__)
    target_link_libraries(rtmidi PRIVATE asound pthread)
elseif (APPLE)
    target_compile_definitions(rtaudio PRIVATE __MACOSX_CORE__)
elseif (WIN32)
    target_compile_definitions(rtaudio PRIVATE __WINDOWS_WASAPI__)
endif()

find_package(SDL2 QUIET)

add_executable(whistle_to_midi
    src/main.cpp
    src/AudioEngine.cpp
    src/YINDetector.cpp
    src/NoteTracker.cpp
    src/MidiOutput.cpp
)

target_include_directories(whistle_to_midi PRIVATE src)

target_link_libraries(whistle_to_midi
    PRIVATE
    rtaudio
    rtmidi
)

if (SDL2_FOUND)
    target_sources(whistle_to_midi PRIVATE src/GuiWindow.cpp)
    target_compile_definitions(whistle_to_midi PRIVATE WHISTLE_TO_MIDI_ENABLE_GUI=1)
    target_link_libraries(whistle_to_midi PRIVATE SDL2::SDL2)
endif()
