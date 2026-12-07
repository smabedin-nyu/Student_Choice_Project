#include "Entity.h"
#include <cstdlib>

extern Sound gDamageSound;
extern Sound gExplosionSound;

Entity::Entity(Vector2 position, const char *path,
               bool player, AIType aiType)
    : mPosition(position),
      mTexture(LoadTexture(path)),
      mHealth(player ? 6 : 2),
      mPlayer(player),
      mAIType(aiType) {
    if(mPlayer) {
        mShieldTexture = LoadTexture("assets/shield.png");
    }
}

Entity::~Entity() {
    UnloadTexture(mTexture);

    if(mPlayer && mShieldTexture.id) {
        UnloadTexture(mShieldTexture);
    }
}

void Entity::setAction(Action action) {
    if(mAction != action) {
        mAction = action;
        mAnimationTime = 0;
    }
}

void Entity::move(Vector2 movement) {
    mMovement = movement;

    if(mAction == ATTACKING ||
       mAction == HURT ||
       mAction == DYING)
        return;

    if(GetLength(movement) > 0) {

        if(fabsf(movement.x) > fabsf(movement.y)) {

            mDirection = movement.x > 0 ? RIGHT : LEFT;

        }
        else {

            mDirection = movement.y > 0 ? DOWN : UP;
        }
    }
}

void Entity::follow(const Entity &target) {
    if(isBeingKnockedBack() || mAction == HURT || mAction == DYING)
        return;

    Vector2 d = Vector2Subtract(
        target.getPosition(), mPosition
    );

    if(GetLength(d) > 34) {

        Normalise(&d);
        move(d);

    }
    else {

        move({0,0});
    }
}

void Entity::chooseWanderCircle(Map *map) {
    mWanderRadius = 45.0f + rand()%46;

    mWanderAngle =
        (float)rand()/RAND_MAX * 6.2831853f;

    mWanderCenter = {
        mPosition.x - mWanderRadius*cosf(mWanderAngle),
        mPosition.y - mWanderRadius*sinf(mWanderAngle)
    };

    float margin = mWanderRadius + 22;

    mWanderCenter.x = fmaxf(
        map->getLeftBoundary() + margin,
        fminf(
            map->getRightBoundary() - margin,
            mWanderCenter.x
        )
    );

    mWanderCenter.y = fmaxf(
        map->getTopBoundary() + margin,
        fminf(
            map->getBottomBoundary() - margin,
            mWanderCenter.y
        )
    );

    mWanderTimer =
        3.0f + (float)rand()/RAND_MAX * 3.0f;
}

void Entity::wander(float dt, Map *map) {
    if(isBeingKnockedBack() || mAction == HURT)
        return;

    if(mWanderTimer <= 0)
        chooseWanderCircle(map);

    mWanderTimer -= dt;

    mWanderAngle +=
        WANDER_SPEED / mWanderRadius * dt;

    Vector2 goal = {

        mWanderCenter.x +
            mWanderRadius*cosf(mWanderAngle),

        mWanderCenter.y +
            mWanderRadius*sinf(mWanderAngle)
    };

    Vector2 d = Vector2Subtract(goal,mPosition);

    if(GetLength(d) > 0)
        Normalise(&d);

    move(d);
}

void Entity::ambush(const Entity &target,
                    float dt, Map *map) {
    if(isBeingKnockedBack() ||
       mAction == HURT ||
       mAction == DYING)
        return;

    Vector2 d = Vector2Subtract(
        target.getPosition(), mPosition
    );

    float distance = GetLength(d);

    if(!mStatueActive) {
        if(distance > STATUE_RANGE)
            return;

        mStatueActive = true;
        mStatueTimer = 0;
    }

    if(fabsf(d.x) > fabsf(d.y)) {
        mDirection = d.x > 0 ? RIGHT : LEFT;

    }
    else {
        mDirection = d.y > 0 ? DOWN : UP;
    }

    mStatueTimer += dt;

    if(mStatueTimer < STATUE_INTERVAL)
        return;

    mStatueTimer = 0;

    if(distance < 42)
        return;

    switch(mDirection) {
        case LEFT:
            mPosition.x -= fminf(
                STATUE_STEP, fabsf(d.x)
            );
            break;

        case RIGHT:
            mPosition.x += fminf(
                STATUE_STEP, fabsf(d.x)
            );
            break;

        case UP:
            mPosition.y -= fminf(
                STATUE_STEP, fabsf(d.y)
            );
            break;

        case DOWN:
            mPosition.y += fminf(
                STATUE_STEP, fabsf(d.y)
            );
            break;
    }

    clampPosition(map);
}

bool Entity::faces(Vector2 target) const {
    Vector2 d = Vector2Subtract(target,mPosition);

    Vector2 f =
        mDirection == UP ? Vector2{0,-1} :
        mDirection == DOWN ? Vector2{0,1} :
        mDirection == LEFT ? Vector2{-1,0} :
                             Vector2{1,0};

    return d.x*f.x + d.y*f.y > 0 &&
           d.x*f.x + d.y*f.y >=
           fabsf(d.x*f.y - d.y*f.x);
}

void Entity::updateShield(float dt, bool shieldHeld) {
    if(!mPlayer || mHealth <= 0)
        return;

    mShieldCooldown = fmaxf(
        0, mShieldCooldown - dt
    );

    if(!shieldHeld &&
       mShieldHealth < MAX_SHIELD_HEALTH) {

        mShieldRegenTimer += dt;

        if(mShieldRegenTimer >= SHIELD_REGEN_INTERVAL) {

            ++mShieldHealth;
            mShieldRegenTimer = 0;
        }

    }
    else {

        mShieldRegenTimer = 0;
    }
}

void Entity::repel(Vector2 source) {
    if(mPlayer || mHealth <= 0)
        return;

    Vector2 d = Vector2Subtract(
        mPosition, source
    );

    float distance = GetLength(d);

    if(distance > 0) {

        Normalise(&d);

    }
    else {

        d = {0,1};
    }

    if(distance < SHIELD_RADIUS) {

        mPosition = Vector2Add(
            source,
            Vector2Scale(d,SHIELD_RADIUS)
        );
    }

    mKnockbackVelocity = Vector2Scale(
        d, SHIELD_PUSH_SPEED
    );

    mKnockbackTime = SHIELD_PUSH_DURATION;

    mMovement = {0,0};

    mWanderTimer = 0;
}

bool Entity::hit(Vector2 source) {
    if(mHealth <= 0)
        return false;

    if(isShieldActive()) {
        if(mShieldCooldown <= 0) {
            --mShieldHealth;
            mShieldCooldown = SHIELD_HIT_COOLDOWN;
            mShieldRegenTimer = 0;
            if(mShieldHealth <= 0) {
                mShieldHealth = 0;
                mInvulnerability = 1;

                setAction(IDLE);
            }
        }

        return false;
    }

    if(mInvulnerability > 0)
        return false;

    --mHealth;

    if(mHealth <= 0) {

        PlaySound(gExplosionSound);
    }
    else {

        PlaySound(gDamageSound);
    }

    mInvulnerability = mPlayer ? 1.0f : 0.25f;

    if(mHealth > 0) {
        Vector2 d = Vector2Subtract(
            mPosition, source
        );

        if(GetLength(d) > 0) {
            Normalise(&d);

        }
        else {
            d = {0,1};
        }

        if(mPlayer) {
            mKnockbackVelocity = Vector2Scale(
                d, KNOCKBACK_SPEED
            );

            mKnockbackTime = KNOCKBACK_DURATION;
        }

        else {
            float distance;

            if(mAIType == FOLLOWER) {
                distance = GOBLIN_KNOCKBACK_DISTANCE;
            }
            else if(mAIType == WANDERER) {
                distance = BAT_KNOCKBACK_DISTANCE;
            }
            else {
                distance = STATUE_KNOCKBACK_DISTANCE;
            }

            float speed =
                distance / ENEMY_KNOCKBACK_DURATION;

            mKnockbackVelocity = Vector2Scale(
                d, speed
            );

            mKnockbackTime =
                ENEMY_KNOCKBACK_DURATION;

            mMovement = {0,0};
        }
    }

    setAction(mHealth == 0 ? DYING : HURT);

    return true;
}


void Entity::clampPosition(Map *map) {
    mPosition.x = fmaxf(
        map->getLeftBoundary() + 22,
        fminf(
            map->getRightBoundary() - 22,
            mPosition.x
        )
    );

    mPosition.y = fmaxf(
        map->getTopBoundary() + 22,
        fminf(
            map->getBottomBoundary() - 22,
            mPosition.y
        )
    );
}

void Entity::update(float dt, Map *map) {
    mAnimationTime += dt;
    mInvulnerability = fmaxf(
        0, mInvulnerability - dt
    );

    if(mAction == DYING)
        return;

    if(mKnockbackTime > 0) {
        float step = fminf(dt,mKnockbackTime);

        mPosition = Vector2Add(
            mPosition,
            Vector2Scale(mKnockbackVelocity,step)
        );

        mKnockbackTime = fmaxf(
            0, mKnockbackTime - step
        );

        clampPosition(map);

        return;
    }

    if(mAction == HURT &&
       mAnimationTime >= 0.4f) {
        setAction(IDLE);
    }

    if(mAction == ATTACKING &&
       mAnimationTime >= 0.3f) {
        setAction(IDLE);
    }

    if(mAction == HURT || mAction == ATTACKING)
        return;

    if(!mPlayer && mAIType == STATUE)
        return;

    if(mAction != BLOCKING) {
        setAction(
            GetLength(mMovement) > 0
                ? WALKING
                : IDLE
        );
    }

    Vector2 d = mMovement;
    if(GetLength(d) > 1)
        Normalise(&d);

    float speed = mPlayer
        ? (mAction == BLOCKING ? 95 : 190)
        : (mAIType == WANDERER ? WANDER_SPEED : 80);
    mPosition = Vector2Add(
        mPosition,
        Vector2Scale(d,speed*dt)
    );

    clampPosition(map);
}

void Entity::render() {
    if(!mPlayer && mHealth <= 0)
        return;

    if(isShieldActive()) {
        DrawTexturePro(
            mShieldTexture,
            {
                0,
                0,
                (float)mShieldTexture.width,
                (float)mShieldTexture.height
            },
            {
                mPosition.x,
                mPosition.y,
                SHIELD_SIZE,
                SHIELD_SIZE
            },
            {
                SHIELD_SIZE/2,
                SHIELD_SIZE/2
            },

            0,
            WHITE
        );
    }

    int frame, rows, cols;
    float w, h;
    Color tint = WHITE;

    if(mPlayer) {
        rows = 5;
        cols = 8;
        w = 76;
        h = 76;
        int dir =
            mDirection == UP ? 0 :
            mDirection == LEFT ? 1 :
            mDirection == DOWN ? 2 : 3;

        if(mAction == HURT || mAction == DYING) {

            int step = (int)(mAnimationTime*10);

            if(step > 3)
                step = 3;

            frame =
                (mAction == HURT ? 32 : 36) + step;
        }

        else {
            Action a = mAction == BLOCKING
                ? (GetLength(mMovement) > 0
                    ? WALKING
                    : IDLE)
                : mAction;

            frame = (int)a*8 +
                    dir*2 +
                    ((int)(mAnimationTime*8)%2);
        }
    }

    else if(mAIType == WANDERER) {
        rows = 2;
        cols = 3;
        w = 85;
        h = 42.5f;
        int frames[] = {0,1,2,1};

        frame = frames[
            (int)(mAnimationTime*10)%4
        ];

        if(mAction == HURT) {

            frame += 3;
        }
    }

    else if(mAIType == STATUE) {
        rows = 1;
        cols = 8;
        w = 70;
        h = 186.5f;
        int dir =
            mDirection == LEFT ? 0 :
            mDirection == DOWN ? 1 :
            mDirection == RIGHT ? 2 : 3;

        frame = dir*2 + (mStatueActive ? 1 : 0);
    }

    else {
        rows = 3;
        cols = 4;
        w = 100;
        h = 66.7f;
        int dir =
            mDirection == DOWN ? 0 :
            mDirection == LEFT ? 1 :
            mDirection == UP ? 2 : 3;

        if(mAction == HURT) {
            frame = 8 + dir;
        }

        else if(mAction == WALKING) {
            int walkFrame =
                (int)(mAnimationTime*8)%2;

            frame = walkFrame*4 + dir;
        }

        else {
            frame = dir;
        }
    }

    Rectangle src = getUVRectangle(
        &mTexture,frame,rows,cols
    );

    DrawTexturePro(
        mTexture,
        src,
        {mPosition.x,mPosition.y,w,h},
        {w/2,h/2},
        0,
        tint
    );
}