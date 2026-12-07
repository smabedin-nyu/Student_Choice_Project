#ifndef GAMELEVEL_H
#define GAMELEVEL_H

#include "../CS3113/Scene.h"
#include <cstdlib>
#include <vector>

class GameLevel : public Scene {
protected:
    int mLevel;

    unsigned int mTiles[256];

    Map *mMap = nullptr;
    Entity *mPlayer = nullptr;

    std::vector<Entity*> mEnemies;

    Vector2 mMovement{};

    bool mAttack = false;
    bool mShield = false;

    float mCooldown = 0;

    int mStartingHealth = 6;
    int mStartingShield = 3;

    int mTotalEnemies = 0;

    bool mNextLevel = false;

    void initialiseLevel(const char *mapPath);
    void spawnEnemy(AIType type, const char *path);

    float mDeathTimer = 0.0f;

    static constexpr float DEATH_DURATION = 2.0f;

public:
    GameLevel(int level) : mLevel(level) {}

    virtual void initialise() override = 0;

    void input() override;
    void update(float dt) override;
    void render() override;
    void shutdown() override;
    void hud() override;

    bool usesShader() const override;
    Vector2 lightPosition() const override;

    int remaining() const;

    bool isCleared() const;
    bool isDead() const;
    bool shouldAdvance() const;

    int getPlayerHealth() const;
    int getPlayerShield() const;

    void setStartingStats(int health, int shield);

    bool isPlayerDying() const override;

    float deathProgress() const override;
};

#endif
