#ifndef ENTITY_H
#define ENTITY_H

#include "Map.h"

enum Direction { LEFT, UP, RIGHT, DOWN };
enum Action { IDLE, WALKING, ATTACKING, BLOCKING, HURT, DYING };
enum AIType { FOLLOWER, WANDERER, STATUE };

class Entity {

    Vector2 mPosition, mMovement{};
    Texture2D mTexture, mShieldTexture{};
    Direction mDirection = DOWN;
    Action mAction = IDLE;
    float mAnimationTime = 0;
    float mInvulnerability = 0;
    int mHealth;
    bool mPlayer;
    AIType mAIType;
    Vector2 mKnockbackVelocity{};
    float mKnockbackTime = 0;
    Vector2 mWanderCenter{};
    float mWanderRadius = 0;
    float mWanderAngle = 0;
    float mWanderTimer = 0;
    bool mStatueActive = false;
    float mStatueTimer = 0;
    int mShieldHealth = 3;
    float mShieldCooldown = 0;
    float mShieldRegenTimer = 0;

    static constexpr float WANDER_SPEED = 110.0f;
    static constexpr float KNOCKBACK_SPEED = 240.0f;
    static constexpr float KNOCKBACK_DURATION = 0.15f;
    static constexpr float STATUE_RANGE = 160.0f;
    static constexpr float STATUE_STEP = 40.0f;
    static constexpr float STATUE_INTERVAL = 0.8f;
    static constexpr int MAX_SHIELD_HEALTH = 3;
    static constexpr float SHIELD_HIT_COOLDOWN = 1.0f;
    static constexpr float SHIELD_REGEN_INTERVAL = 6.0f;
    static constexpr float SHIELD_SIZE = 150.0f;
    static constexpr float SHIELD_RADIUS = 65.0f;
    static constexpr float SHIELD_PUSH_SPEED = 300.0f;
    static constexpr float SHIELD_PUSH_DURATION = 0.2f;
    static constexpr float ENEMY_KNOCKBACK_DURATION = 0.15f;
    static constexpr float GOBLIN_KNOCKBACK_DISTANCE = 20.0f;
    static constexpr float BAT_KNOCKBACK_DISTANCE = 35.0f;
    static constexpr float STATUE_KNOCKBACK_DISTANCE = 8.0f;

    void chooseWanderCircle(Map *map);
    void clampPosition(Map *map);

public:

    Entity(Vector2 position, const char *path,
           bool player, AIType aiType = FOLLOWER);

    ~Entity();

    void update(float dt, Map *map);
    void render();
    void move(Vector2 movement);
    void follow(const Entity &target);
    void wander(float dt, Map *map);
    void ambush(const Entity &target, float dt, Map *map);
    void setAction(Action action);
    bool hit(Vector2 source);
    bool faces(Vector2 target) const;
    void updateShield(float dt, bool shieldHeld);
    void repel(Vector2 source);
    bool isBeingKnockedBack() const {
        return mKnockbackTime > 0;
    }

    bool isShieldActive() const {
        return mPlayer &&
               mAction == BLOCKING &&
               mShieldHealth > 0;
    }

    float getShieldRadius() const {
        return SHIELD_RADIUS;
    }

    int getShieldHealth() const {
        return mShieldHealth;
    }

    AIType getAIType() const {
        return mAIType;
    }

    Vector2 getPosition() const {
        return mPosition;
    }

    int getHealth() const {
        return mHealth;
    }

    Action getAction() const {
        return mAction;
    }

    float getAnimationTime() const {
        return mAnimationTime;
    }

    void setHealth(int health) {

        mHealth = health < 0 ? 0 :
                health > 6 ? 6 : health;
    }

    void setShieldHealth(int health) {

        mShieldHealth = health < 0 ? 0 :
                        health > MAX_SHIELD_HEALTH
                            ? MAX_SHIELD_HEALTH
                            : health;
    }
};

#endif