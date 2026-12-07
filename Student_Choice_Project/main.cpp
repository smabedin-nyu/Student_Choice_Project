#include "CS3113/ShaderProgram.h"

#include "Scenes/Menu.h"
#include "Scenes/Level1.h"
#include "Scenes/Level2.h"
#include "Scenes/Level3.h"
#include "Scenes/Death.h"
#include "Scenes/Win.h"

#include <ctime>
#include <cstdlib>

constexpr int SCREEN_WIDTH = 800;
constexpr int SCREEN_HEIGHT = 800;

constexpr int FPS = 120;

constexpr float FIXED_TIMESTEP = 1.0f/60.0f;

Music gBackgroundMusic;

Sound gSwordSound;
Sound gShieldSound;
Sound gDamageSound;
Sound gExplosionSound;

Scene *gCurrentScene = nullptr;

void switchScene(Scene *scene) {

    if(gCurrentScene != nullptr)
        gCurrentScene->shutdown();

    gCurrentScene = scene;

    gCurrentScene->initialise();
}

void advanceLevel(
    GameLevel *current,
    GameLevel *next
) {
    int health = current->getPlayerHealth() + 1;

    int shield = current->getPlayerShield() + 1;

    next->setStartingStats(health,shield);

    switchScene(next);
}

int main() {
    InitWindow(
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        "Student_Choice_Project"
    );

    InitAudioDevice();

    gBackgroundMusic = LoadMusicStream("assets/background.mp3");

    gSwordSound = LoadSound("assets/sword.wav");
    gShieldSound = LoadSound("assets/shield.wav");
    gDamageSound = LoadSound("assets/damage.wav");
    gExplosionSound = LoadSound("assets/explosion.wav");

    gBackgroundMusic.looping = true;

    SetMusicVolume(gBackgroundMusic, 0.33f);

    SetSoundVolume(gSwordSound, 0.7f);
    SetSoundVolume(gShieldSound, 0.7f);
    SetSoundVolume(gDamageSound, 0.7f);
    SetSoundVolume(gExplosionSound, 0.7f);

    PlayMusicStream(gBackgroundMusic);

    SetTargetFPS(FPS);

    srand((unsigned int)time(nullptr));

    ShaderProgram shader;

    shader.load(
        "shaders/vertex.glsl",
        "shaders/fragment.glsl"
    );

    Menu menu;

    Level1 level1;
    Level2 level2;
    Level3 level3;

    Death death;
    Win win;

    switchScene(&menu);

    float previous = (float)GetTime();
    float accumulator = 0;
    while(!WindowShouldClose() &&
          !IsKeyPressed(KEY_Q)) {
        UpdateMusicStream(gBackgroundMusic);
        gCurrentScene->input();
        gCurrentScene->input();
        float now = (float)GetTime();
        accumulator += fminf(
            now-previous,
            0.25f
        );

        previous = now;

        while(accumulator >= FIXED_TIMESTEP) {
            gCurrentScene->update(FIXED_TIMESTEP);

            accumulator -= FIXED_TIMESTEP;
        }

        if(gCurrentScene == &menu) {
            if(menu.shouldStart()) {
                level1.setStartingStats(6,3);

                switchScene(&level1);

                accumulator = 0;
            }
        }

        else if(gCurrentScene == &level1) {
            if(level1.isDead()) {
                switchScene(&death);
                accumulator = 0;
            }

            else if(level1.shouldAdvance()) {
                advanceLevel(&level1,&level2);
                accumulator = 0;
            }
        }

        else if(gCurrentScene == &level2) {
            if(level2.isDead()) {
                switchScene(&death);
                accumulator = 0;
            }

            else if(level2.shouldAdvance()) {
                advanceLevel(&level2,&level3);
                accumulator = 0;
            }
        }

        else if(gCurrentScene == &level3) {
            if(level3.isDead()) {
                switchScene(&death);
                accumulator = 0;
            }

            else if(level3.shouldAdvance()) {
                switchScene(&win);
                accumulator = 0;
            }
        }

        else if(gCurrentScene == &death) {
            if(death.shouldStart()) {
                switchScene(&menu);
                accumulator = 0;
            }
        }

        else if(gCurrentScene == &win) {
            if(win.shouldStart()) {
                switchScene(&menu);
                accumulator = 0;
            }
        }


        BeginDrawing();

        ClearBackground(BLACK);

        if(gCurrentScene->usesShader()) {
            shader.begin();

            shader.setVector2(
                "lightPosition",
                gCurrentScene->lightPosition()
            );

            shader.setInt(
                "playerDead",
                gCurrentScene->isPlayerDying() ? 1 : 0
            );

            shader.setFloat(
                "deathProgress",
                gCurrentScene->deathProgress()
            );

            gCurrentScene->render();

            shader.end();
        }
        else {
            gCurrentScene->render();
        }

        if(!gCurrentScene->isPlayerDying()) {
            gCurrentScene->hud();
        }

        EndDrawing();
    }

    if(gCurrentScene != nullptr)
        gCurrentScene->shutdown();

    shader.unload();

    StopMusicStream(gBackgroundMusic);

    UnloadMusicStream(gBackgroundMusic);

    UnloadSound(gSwordSound);
    UnloadSound(gShieldSound);
    UnloadSound(gDamageSound);
    UnloadSound(gExplosionSound);

    CloseAudioDevice();

    CloseWindow();

    return 0;
}