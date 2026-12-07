#include "Win.h"

void Win::initialise() {
    mReturn = false;
}

void Win::input() {
    if(IsKeyPressed(KEY_ENTER))
        mReturn = true;
}

void Win::update(float dt) {
}

void Win::render() {
    ClearBackground(Color{0,128,0,255});

    const char *title = "You win";

    const char *instruction =
        "Press enter to return to title or Q to quit game";

    DrawText(
        title,
        (800-MeasureText(title,60))/2,
        370,60,WHITE
    );

    DrawText(
        instruction,
        (800-MeasureText(instruction,22))/2,
        455,22,WHITE
    );
}

bool Win::shouldStart() const {
    return mReturn;
}

void Win::shutdown() {
}