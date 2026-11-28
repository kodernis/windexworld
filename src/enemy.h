#ifndef ENEMY_H
#define ENEMY_H

enum {
    ENEMY_SLIME,
    ENEMY_GOBLIN,
    ENEMY_WOLF,
    ENEMY_SKELETON,
    ENEMY_WARDEN,
    ENEMY_TYPE_COUNT
};

typedef enum {
    ENEMY_IDLE,
    ENEMY_CHASING,
    ENEMY_WINDUP,
    ENEMY_RECOVERY
} EnemyState;

typedef struct {
    int id;
    const char *name;
    char symbol;
    int color;
    int maxHp;
    int attack;
    int defense;
    int rewardGold;
    int rewardXP;
    int detection;
    int windup;
    int recovery;
} EnemyType;

typedef struct {
    const EnemyType *type;
    int x;
    int y;
    int hp;
    EnemyState state;
    int timer;
} Enemy;

const EnemyType *enemyGetType(int id);
Enemy enemyCreate(const EnemyType *type, int x, int y);

#endif
