#include "Level1.h"

void Level1::initialise() {
    initialiseLevel("assets/green_map.png");

    for(int i = 0; i < 5; i++) {
        spawnEnemy(
            FOLLOWER,
            "assets/goblin.png"
        );
    }
}