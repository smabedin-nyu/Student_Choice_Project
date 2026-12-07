#ifndef LEVEL2_H
#define LEVEL2_H

#include "GameLevel.h"

class Level2 : public GameLevel {
public:
    Level2() : GameLevel(2) {}

    void initialise() override;
};

#endif