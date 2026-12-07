#ifndef DEATH_H
#define DEATH_H

#include "../CS3113/Scene.h"

class Death : public Scene {
private:
    bool mReturn = false;

public:
    void initialise() override;
    void input() override;
    void update(float dt) override;
    void render() override;
    void shutdown() override;

    bool shouldStart() const override;
};

#endif