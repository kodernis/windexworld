#include "enemy.h"
#include "color.h"
#include <stddef.h>

// Parametre vsetkych piatich druhov nepriatelov.
static const EnemyType types[ENEMY_TYPE_COUNT] = {
    {
        .id = ENEMY_SLIME,
        .name = "Slime",
        .symbol = 's',
        .color = COLOR_GREEN,
        .maxHp = 24,
        .attack = 7,
        .defense = 1,
        .rewardGold = 10,
        .rewardXP = 20,
        .detection = 5,
        .windup = 2,
        .recovery = 3,
    },
    {
        .id = ENEMY_GOBLIN,
        .name = "Goblin",
        .symbol = 'g',
        .color = COLOR_RED,
        .maxHp = 38,
        .attack = 12,
        .defense = 3,
        .rewardGold = 18,
        .rewardXP = 35,
        .detection = 7,
        .windup = 2,
        .recovery = 3,
    },
    {
        .id = ENEMY_WOLF,
        .name = "Wolf",
        .symbol = 'w',
        .color = COLOR_YELLOW,
        .maxHp = 32,
        .attack = 14,
        .defense = 2,
        .rewardGold = 16,
        .rewardXP = 35,
        .detection = 9,
        .windup = 2,
        .recovery = 2,
    },
    {
        .id = ENEMY_SKELETON,
        .name = "Skeleton",
        .symbol = 'k',
        .color = COLOR_WHITE,
        .maxHp = 48,
        .attack = 16,
        .defense = 5,
        .rewardGold = 24,
        .rewardXP = 45,
        .detection = 7,
        .windup = 2,
        .recovery = 3,
    },
    {
        .id = ENEMY_WARDEN,
        .name = "Ash Warden",
        .symbol = 'W',
        .color = COLOR_MAGENTA,
        .maxHp = 145,
        .attack = 25,
        .defense = 8,
        .rewardGold = 90,
        .rewardXP = 110,
        .detection = 9,
        .windup = 2,
        .recovery = 3,
    }
};

const EnemyType *enemyGetType(int id) {
    if (id < 0 || id >= ENEMY_TYPE_COUNT) {
        return NULL;
    }

    return &types[id];
}

Enemy enemyCreate(const EnemyType *type, int x, int y) {
    Enemy enemy = {
        .type = type,
        .x = x,
        .y = y,
        .hp = type->maxHp,
        .state = ENEMY_IDLE,
    };
    return enemy;
}
