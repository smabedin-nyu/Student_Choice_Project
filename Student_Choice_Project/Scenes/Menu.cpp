#include "Menu.h"

void Menu::initialise() {
    mStart = false;
}

void Menu::input() {
    if(IsKeyPressed(KEY_ENTER))
        mStart = true;
}

void Menu::update(float dt) {
}

void Menu::render() {
    ClearBackground(BLACK);

    const char* title1 = "Student Choice Project:";
    const char* title2 = "Legend of Zelda";
    const char* title3 = "Link's Dumbahh Sidequest";
    const char* start = "Press enter to start or i for infinite mode";

    const char* controls1 = "WASD - Move";
    const char* controls2 = "O - Sword Attack";
    const char* controls3 = "P - Hold Magic Shield";
    const char* controls4 = "Q - Quit Game";

    const char* objective1 = "Defeat all enemies to advance";

    DrawText(title1,
            (GetScreenWidth()-MeasureText(title1,40))/2,
            270,40,RED);

    DrawText(title2,
            (GetScreenWidth()-MeasureText(title2,50))/2,
            325,50,RED);

    DrawText(title3,
            (GetScreenWidth()-MeasureText(title3,40))/2,
            380,40,RED);

    DrawText(start,
            (GetScreenWidth()-MeasureText(start,26))/2,
            484,26,GREEN);

    DrawText(controls1,
            (GetScreenWidth()-MeasureText(controls1,20))/2,
            540,20,WHITE);

    DrawText(controls2,
            (GetScreenWidth()-MeasureText(controls2,20))/2,
            570,20,WHITE);

    DrawText(controls3,
            (GetScreenWidth()-MeasureText(controls3,20))/2,
            600,20,WHITE);

    DrawText(controls4,
            (GetScreenWidth()-MeasureText(controls4,20))/2,
            630,20,WHITE);

    DrawText(objective1,
            (GetScreenWidth()-MeasureText(objective1,20))/2,
            680,20,YELLOW);
}

bool Menu::shouldStart() const {
    return mStart;
}

void Menu::shutdown() {
}