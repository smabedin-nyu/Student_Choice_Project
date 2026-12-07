#ifndef LEVEL1_H
#define LEVEL1_H

#include "GameLevel.h"

class Level1 : public GameLevel {
public:
    Level1() : GameLevel(1) {}

    void initialise() override;
};

#endif