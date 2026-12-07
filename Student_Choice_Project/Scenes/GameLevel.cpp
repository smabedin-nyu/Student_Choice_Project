#include "GameLevel.h"

extern Sound gSwordSound;
extern Sound gShieldSound;

void GameLevel::setStartingStats(int health, int shield) {
    mStartingHealth = health;
    mStartingShield = shield;
}

void GameLevel::initialiseLevel(const char *mapPath) {
    for(int i = 0; i < 256; i++)
        mTiles[i] = 1;

    mMap = new Map(
        1,1,mTiles,
        mapPath,
        640,1,1,{400,400}
    );

    mPlayer = new Entity(
        {400,400},
        "assets/player.png",
        true
    );

    mPlayer->setHealth(mStartingHealth);
    mPlayer->setShieldHealth(mStartingShield);

    mCooldown = 0;
    mAttack = false;
    mShield = false;
    mNextLevel = false;
    mMovement = {0,0};

    mTotalEnemies = 0;

    mDeathTimer = 0.0f;
}

void GameLevel::spawnEnemy(
    AIType type, const char *path
) {

    Vector2 p;
    bool valid;

    do {

        p = {
            (float)(110 + rand()%581),
            (float)(110 + rand()%581)
        };

        valid = Vector2Distance(
            p,mPlayer->getPosition()
        ) > 150;

        for(auto e : mEnemies) {

            if(Vector2Distance(
                p,e->getPosition()
            ) < 65) {

                valid = false;
            }
        }

    } while(!valid);

    mEnemies.push_back(
        new Entity(p,path,false,type)
    );

    mTotalEnemies++;
}

int GameLevel::remaining() const {
    int n = 0;

    for(auto e : mEnemies) {

        if(e->getHealth() > 0)
            ++n;
    }

    return n;
}

bool GameLevel::isCleared() const {
    return remaining() == 0;
}

bool GameLevel::isDead() const {
    return mPlayer->getHealth() == 0 &&
           mDeathTimer >= DEATH_DURATION;
}

bool GameLevel::shouldAdvance() const {
    return mNextLevel;
}

int GameLevel::getPlayerHealth() const {
    return mPlayer->getHealth();
}

int GameLevel::getPlayerShield() const {
    return mPlayer->getShieldHealth();
}

void GameLevel::input() {
    if(mPlayer->getHealth() == 0)
        return;

    if(isCleared()) {
        mMovement = {0,0};
        mAttack = false;
        mShield = false;

        if(IsKeyPressed(KEY_ENTER))
            mNextLevel = true;

        return;
    }

    mMovement = {
        (float)(IsKeyDown(KEY_D) -
                IsKeyDown(KEY_A)),

        (float)(IsKeyDown(KEY_S) -
                IsKeyDown(KEY_W))
    };

    mShield = IsKeyDown(KEY_P);

    if(IsKeyPressed(KEY_O))
        mAttack = true;
}

void GameLevel::update(float dt) {
    if(mPlayer->getHealth() <= 0) {
        mDeathTimer += dt;

        mPlayer->update(dt, mMap);

        return;
    }
    if(isCleared()) {
        mMovement = {0,0};
        mAttack = false;
        mShield = false;

        mPlayer->move({0,0});
        if(mPlayer->getAction() != ATTACKING) {

            mPlayer->setAction(IDLE);
        }

        mPlayer->update(dt,mMap);

        return;
    }
    mCooldown = fmaxf(0,mCooldown-dt);

    mPlayer->updateShield(dt,mShield);

    mPlayer->move(mMovement);

    Action a = mPlayer->getAction();

    if(a != HURT && a != ATTACKING) {
        bool shieldAvailable =
            mShield &&
            mPlayer->getShieldHealth() > 0;

        if(shieldAvailable && !mPlayer->isShieldActive()) {
        PlaySound(gShieldSound);
        }
        mPlayer->setAction(
            shieldAvailable ? BLOCKING :

            (GetLength(mMovement) > 0
                ? WALKING
                : IDLE)
        );

        if(mAttack &&
           !shieldAvailable &&
           mCooldown <= 0) {
            mPlayer->setAction(ATTACKING);
            mCooldown = 0.45f;
            PlaySound(gSwordSound);

            for(auto e : mEnemies) {
                if(e->getHealth() > 0 &&

                   Vector2Distance(
                       e->getPosition(),
                       mPlayer->getPosition()
                   ) < 85 &&

                   mPlayer->faces(e->getPosition())) {
                    e->hit(mPlayer->getPosition());
                }
            }
        }
    }

    mAttack = false;

    if(isCleared()) {
        mMovement = {0,0};
        mShield = false;

        mPlayer->move({0,0});
        mPlayer->update(dt,mMap);

        return;
    }

    mPlayer->update(dt,mMap);

    bool shieldActive = mPlayer->isShieldActive();

    for(auto e : mEnemies) {
        if(e->getHealth() == 0)
            continue;
        if(shieldActive && Vector2Distance(
               e->getPosition(),
               mPlayer->getPosition()
           ) <= mPlayer->getShieldRadius()) {
            if(mPlayer->isShieldActive()) {
                mPlayer->hit(e->getPosition());
            }

            e->repel(mPlayer->getPosition());

            e->update(dt,mMap);

            continue;
        }

        if(e->getAIType() == FOLLOWER) {
            e->follow(*mPlayer);
        }

        else if(e->getAIType() == WANDERER) {
            e->wander(dt,mMap);
        }

        else if(e->getAIType() == STATUE) {
            e->ambush(*mPlayer,dt,mMap);
        }

        e->update(dt,mMap);

        float distance = Vector2Distance(
            e->getPosition(),
            mPlayer->getPosition()
        );

        if(shieldActive &&
           distance <= mPlayer->getShieldRadius()) {
            if(mPlayer->isShieldActive()) {
                mPlayer->hit(e->getPosition());
            }

            e->repel(mPlayer->getPosition());

            e->update(0,mMap);

            continue;
        }

        if(distance < 42 && !(mPlayer->getAction() == ATTACKING &&
             mPlayer->faces(e->getPosition()))) {
            mPlayer->hit(e->getPosition());
        }

        if(mPlayer->getHealth() == 0)
            break;
    }
}
void GameLevel::render() {
    mMap->render();

    for(auto e : mEnemies)
        e->render();

    mPlayer->render();
}

void GameLevel::hud() {
    DrawText(
        TextFormat(
            "HP: %i / 6",
            mPlayer->getHealth()
        ),
        80,25,24,WHITE
    );

    DrawText(
        TextFormat(
            "Magic: %i / 3",
            mPlayer->getShieldHealth()
        ),
        80,50,20,SKYBLUE
    );

    const char *levelText =
        TextFormat("LEVEL %i",mLevel);

    DrawText(
        levelText,
        (800-MeasureText(levelText,24))/2,
        25,24,WHITE
    );

    DrawText(
        TextFormat(
            "Enemies: %i / %i",
            remaining(),
            mTotalEnemies
        ),
        480,25,24,WHITE
    );

    const char *controls =
        "WASD Move   O Sword   P Magic Shield   Q Quit";

    DrawText(
        controls,
        (800-MeasureText(controls,20))/2,
        750,20,WHITE
    );

    if(isCleared() && mPlayer->getHealth() > 0) {
        const char *message = "LEVEL CLEARED";

        DrawText(
            message,
            (800-MeasureText(message,36))/2,
            340,36,WHITE
        );

        const char *instruction = "Press enter to continue";

        DrawText(
            instruction,
            (800-MeasureText(instruction,22))/2,
            395,22,WHITE
        );
    }
}

bool GameLevel::usesShader() const {
    return true;
}

Vector2 GameLevel::lightPosition() const {
    return mPlayer->getPosition();
}

bool GameLevel::isPlayerDying() const {
    return mPlayer->getHealth() <= 0;
}

float GameLevel::deathProgress() const {
    return fminf(
        mDeathTimer / DEATH_DURATION,
        1.0f
    );
}

void GameLevel::shutdown() {
    for(auto e : mEnemies)
        delete e;

    mEnemies.clear();

    delete mPlayer;
    mPlayer = nullptr;

    delete mMap;
    mMap = nullptr;
}

