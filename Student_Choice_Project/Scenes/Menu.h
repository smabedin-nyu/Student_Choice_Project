#ifndef MENU_H
#define MENU_H

#include "../CS3113/Scene.h"

class Menu : public Scene {
private:
    bool mStart = false;

public:
    void initialise() override;
    void input() override;
    void update(float dt) override;
    void render() override;
    void shutdown() override;

    bool shouldStart() const override;
};

#endif
