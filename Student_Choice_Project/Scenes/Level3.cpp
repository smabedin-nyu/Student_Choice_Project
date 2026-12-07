#include "Level3.h"

void Level3::initialise() {
    initialiseLevel("assets/red_map.png");

    for(int i = 0; i < 6; i++) {
        spawnEnemy(
            FOLLOWER,
            "assets/goblin.png"
        );
    }

    for(int i = 0; i < 4; i++) {
        spawnEnemy(
            WANDERER,
            "assets/bat.png"
        );
    }

    for(int i = 0; i < 3; i++) {
        spawnEnemy(
            STATUE,
            "assets/statue.png"
        );
    }
}