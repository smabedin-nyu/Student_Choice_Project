#include "Level2.h"

void Level2::initialise() {
    initialiseLevel("assets/blue_map.png");
    for(int i = 0; i < 4; i++) {
        spawnEnemy(
            FOLLOWER,
            "assets/goblin.png"
        );
    }

    for(int i = 0; i < 3; i++) {
        spawnEnemy(
            WANDERER,
            "assets/bat.png"
        );
    }
}