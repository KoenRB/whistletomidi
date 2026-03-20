#include "GuiWindow.h"

#include <SDL2/SDL.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>
#include <thread>

namespace {
float smoothStep(float from, float to, float alpha) {
    return from + (to - from) * alpha;
}
} // namespace

GuiWindow::GuiWindow(AppState& state)
    : state_(state) {}

void GuiWindow::run() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        state_.running.store(false);
        return;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Whistle to MIDI",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        720,
        280,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        SDL_Quit();
        state_.running.store(false);
        return;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        SDL_DestroyWindow(window);
        SDL_Quit();
        state_.running.store(false);
        return;
    }

    float smoothPitchHz = 0.0f;
    float smoothConfidence = 0.0f;

    while (state_.running.load()) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                state_.running.store(false);
            }
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
                state_.running.store(false);
            }
        }

        const bool voiced = state_.voiced.load();
        const float frequency = state_.frequencyHz.load();
        const float confidence = state_.confidence.load();
        const int midiNote = state_.activeMidiNote.load();

        const float targetPitch = voiced ? frequency : 0.0f;
        const float targetConfidence = voiced ? confidence : 0.0f;
        smoothPitchHz = smoothStep(smoothPitchHz, targetPitch, voiced ? 0.2f : 0.07f);
        smoothConfidence = smoothStep(smoothConfidence, targetConfidence, voiced ? 0.25f : 0.08f);

        SDL_SetRenderDrawColor(renderer, 22, 22, 24, 255);
        SDL_RenderClear(renderer);

        SDL_Rect panel{24, 24, 672, 232};
        SDL_SetRenderDrawColor(renderer, 35, 35, 38, 255);
        SDL_RenderFillRect(renderer, &panel);

        SDL_Rect pitchBar{56, 70, 608, 42};
        SDL_SetRenderDrawColor(renderer, 55, 55, 60, 255);
        SDL_RenderFillRect(renderer, &pitchBar);

        constexpr float kPitchMin = 200.0f;
        constexpr float kPitchMax = 2000.0f;
        const float normalizedPitch = std::clamp((smoothPitchHz - kPitchMin) / (kPitchMax - kPitchMin), 0.0f, 1.0f);
        SDL_Rect pitchFill{56, 70, static_cast<int>(608.0f * normalizedPitch), 42};
        SDL_SetRenderDrawColor(renderer, 70, 170, 250, 255);
        SDL_RenderFillRect(renderer, &pitchFill);

        SDL_Rect confidenceBar{56, 146, 608, 42};
        SDL_SetRenderDrawColor(renderer, 55, 55, 60, 255);
        SDL_RenderFillRect(renderer, &confidenceBar);

        const float normalizedConfidence = std::clamp(smoothConfidence, 0.0f, 1.0f);
        SDL_Rect confidenceFill{56, 146, static_cast<int>(608.0f * normalizedConfidence), 42};
        if (normalizedConfidence > 0.8f) {
            SDL_SetRenderDrawColor(renderer, 82, 190, 105, 255);
        } else if (normalizedConfidence > 0.55f) {
            SDL_SetRenderDrawColor(renderer, 240, 180, 70, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 220, 90, 90, 255);
        }
        SDL_RenderFillRect(renderer, &confidenceFill);

        SDL_Rect status{628, 32, 56, 18};
        if (voiced) {
            SDL_SetRenderDrawColor(renderer, 90, 210, 120, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 90, 90, 95, 255);
        }
        SDL_RenderFillRect(renderer, &status);

        std::ostringstream title;
        title << "Whistle to MIDI";
        if (voiced) {
            title << " | " << static_cast<int>(std::round(smoothPitchHz)) << " Hz"
                  << " | conf " << std::fixed << std::setprecision(2) << normalizedConfidence;
            if (midiNote >= 0) {
                title << " | MIDI " << midiNote;
            }
            title << " | Esc to quit";
        } else {
            title << " | Listening... (Esc quits)";
        }
        SDL_SetWindowTitle(window, title.str().c_str());

        SDL_RenderPresent(renderer);
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}