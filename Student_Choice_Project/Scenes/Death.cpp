#include "Death.h"

void Death::initialise() {
    mReturn = false;
}

void Death::input() {
    if(IsKeyPressed(KEY_ENTER))
        mReturn = true;
}

void Death::update(float dt) {
}

void Death::render() {
    ClearBackground(Color{100,0,0,255});

    const char *title = "You died";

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

bool Death::shouldStart() const {
    return mReturn;
}

void Death::shutdown() {
}