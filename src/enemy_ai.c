#include "combat.h"
#include "random.h"
#include <stdlib.h>

// Mozne smery pohybu: doprava, dolava, dole, hore.
static const int moveX[4] = {1, -1, 0, 0};
static const int moveY[4] = {0, 0, 1, -1};

typedef struct {
    int x;
    int y;
    int firstStep;
} PathStep;

// Hladanie najkratsej cesty pomocou fronty (BFS).
// Pre kazde navstivene policko si pamatame prvy smer pohybu.
static void enemyFindPath(Location *location, Enemy *enemy, const Player *player) {
    PathStep queue[WORLD_WIDTH * WORLD_HEIGHT];
    int visited[WORLD_HEIGHT][WORLD_WIDTH] = {0};
    int count = 1;

    queue[0] = (PathStep){enemy->x, enemy->y, -1};
    visited[enemy->y][enemy->x] = 1;

    for (int i = 0; i < count; i++) {
        for (int direction = 0; direction < 4; direction++) {
            int x = queue[i].x + moveX[direction];
            int y = queue[i].y + moveY[direction];

            // Kontrola hranic je uz vo worldCanWalk().
            if (!worldCanWalk(&location->world, x, y)) {
                continue;
            }
            if (visited[y][x]) {
                continue;
            }

            int firstStep = queue[i].firstStep;
            if (firstStep == -1) {
                firstStep = direction;
            }

            if (x == player->x && y == player->y) {
                // Ak je hrac vedla nepriatela, uz sa neposuvame.
                if (i == 0) {
                    return;
                }
                enemy->x += moveX[firstStep];
                enemy->y += moveY[firstStep];
                return;
            }

            if (locationBlocked(location, x, y) ||
                locationFindPortal(location, x, y)) {
                continue;
            }

            visited[y][x] = 1;
            queue[count] = (PathStep){x, y, firstStep};
            count++;
        }
    }
}

// Ked nepriatel nevidi hraca, prechadza sa po mape.
static void enemyPatrol(Game *game, Location *location, Enemy *enemy) {
    int start = randomBelow(4);

    for (int i = 0; i < 4; i++) {
        int direction = (start + i) % 4;
        int newX = enemy->x + moveX[direction];
        int newY = enemy->y + moveY[direction];

        if (newX == game->player.x && newY == game->player.y) {
            continue;
        }
        if (locationBlocked(location, newX, newY)) {
            continue;
        }
        if (locationFindPortal(location, newX, newY)) {
            continue;
        }

        enemy->x = newX;
        enemy->y = newY;
        return;
    }
}

// Jeden krok spravania nepriatela: priprava utoku, utok alebo pohyb.
static void enemyUpdate(Game *game, Location *location, Enemy *enemy, int index) {
    Player *player = &game->player;

    if (enemy->hp <= 0) {
        return;
    }

    int distance = abs(enemy->x - player->x) + abs(enemy->y - player->y);
    if (enemy->timer > 0) {
        enemy->timer--;
        return;
    }

    if (enemy->state == ENEMY_WINDUP) {
        if (distance == 1) {
            combatDamagePlayer(game, enemy->type->attack);
        }
        enemy->state = ENEMY_RECOVERY;
        enemy->timer = enemy->type->recovery;
    } else if (distance == 1) {
        enemy->state = ENEMY_WINDUP;
        enemy->timer = enemy->type->windup;
        gameMessage(game, "%s prepares to strike!", enemy->type->name);
    } else if (distance <= enemy->type->detection) {
        enemy->state = ENEMY_CHASING;
        enemyFindPath(location, enemy, player);
    } else if ((game->turn + index) % 2 == 0) {
        enemy->state = ENEMY_IDLE;
        enemyPatrol(game, location, enemy);
    }
}

void combatEnemiesTurn(Game *game) {
    Location *location = &game->locations[game->currentLocation];

    for (int i = 0; i < location->enemyCount && game->player.hp > 0; i++) {
        enemyUpdate(game, location, &location->enemies[i], i);
    }

    game->turn++;
}
