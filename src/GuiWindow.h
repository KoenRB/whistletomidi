#pragma once

#include "AppState.h"

class GuiWindow {
public:
    explicit GuiWindow(AppState& state);

    void run();

private:
    AppState& state_;
};
