#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"

class Scene {
public:
    virtual ~Scene() {}

    virtual void initialise() = 0;
    virtual void input() = 0;
    virtual void update(float dt) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;

    virtual void hud() {}

    virtual bool shouldStart() const {
        return false;
    }

    virtual bool usesShader() const {
        return false;
    }

    virtual Vector2 lightPosition() const {
        return {0.0f, 0.0f};
    }

    virtual bool isPlayerDying() const {
        return false;
    }

    virtual float deathProgress() const {
        return 0.0f;
    }
};

#endif
