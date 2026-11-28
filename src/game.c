#include "game.h"
#include "combat.h"
#include "dialogue.h"
#include "ui.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

// Casovanie hry v milisekundach.
#define ENEMY_TICK_MS 650
#define INPUT_WAIT_MS 40
#define MOVE_DELAY_MS 105
#define ATTACK_DELAY_MS 280

// Funguje ako printf, ale ulozi text spravy do hry namiesto vypisania na obrazovku.
void gameMessage(Game *game, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vsnprintf(game->message, sizeof game->message, format, args);
    va_end(args);
}

int gameCreate(Game *game) {
    *game = (Game){0};
    if (!locationsCreate(game->locations)) {
        return 0;
    }

    game->player = playerCreate();
    game->currentLocation = LOC_TOWN;
    return 1;
}

// Prechod na dalsiu mapu. Mrtvi nepriatelia zostavaju porazeni.
int gameUsePortal(Game *game) {
    Player *player = &game->player;
    const Portal *portal = locationFindPortal(
        &game->locations[game->currentLocation], player->x, player->y);
    if (!portal) {
        return 0;
    }

    if (portal->targetLocation < 0 || portal->targetLocation >= LOCATION_COUNT ||
        locationBlocked(&game->locations[portal->targetLocation],
                        portal->targetX, portal->targetY)) {
        gameMessage(game, "The destination is blocked.");
        return 0;
    }

    game->currentLocation = portal->targetLocation;
    player->x = portal->targetX;
    player->y = portal->targetY;
    gameMessage(game, "Entered %s.", game->locations[game->currentLocation].name);
    return 1;
}

int gameOpenChest(Game *game, int index) {
    Location *location = &game->locations[game->currentLocation];
    if (index < 0 || index >= location->chestCount) {
        return 0;
    }

    Chest *chest = &location->chests[index];
    if (abs(game->player.x - chest->x) + abs(game->player.y - chest->y) > 1) {
        return 0;
    }

    if (chest->opened) {
        gameMessage(game, "This chest is already empty.");
        return 0;
    }

    int itemId;
    if (chest->kind == CHEST_RELIC && game->quests[QUEST_LOST_RELIC].state != QUEST_COMPLETED) {
        itemId = RELIC;
    } else {
        itemId = itemRollLoot(1);
    }

    const ItemType *type = itemGetType(itemId);
    Item item = itemCreate(type);
    if (type->category == ITEM_CONSUMABLE) {
        item.quantity = 2;
    }
    if (!inventoryAddItem(&game->player.inventory, item)) {
        gameMessage(game, "Your backpack is full. The chest remains unopened.");
        return 0;
    }

    chest->opened = 1;
    if (chest->kind == CHEST_SUPPLIES) {
        game->player.gold += 25;
    }

    gameRefreshQuests(game);
    const char *extraReward = ".";
    if (chest->kind == CHEST_SUPPLIES) {
        extraReward = " and 25 gold.";
    }

    gameMessage(game, "Found %s x%d%s", item.type->name, item.quantity, extraReward);
    return 1;
}

// Predmety zostavaju na zemi, kym ich hrac nezdvihne klavesom E.
int gamePickupGroundItem(Game *game, int index) {
    if (!game || index < 0 || index >= LOCATION_MAX_DROPS) {
        return 0;
    }

    Location *location = &game->locations[game->currentLocation];
    const GroundItem *drop = &location->drops[index];
    if (!drop->active || !drop->item.type || drop->x != game->player.x ||
        drop->y != game->player.y) {
        return 0;
    }

    // Najprv ulozime kopiu, potom sa predmet vymaze zo zeme.
    Item picked = drop->item;
    if (!locationPickup(location, &game->player.inventory, index)) {
        gameMessage(game, "No room in the backpack. The item remains on the ground.");
        return 0;
    }

    gameRefreshQuests(game);
    gameMessage(game, "Picked up %s x%d.", picked.type->name, picked.quantity);

    return 1;
}

// Stlacenie E: najprv skusime zdvihnut predmet, potom NPC alebo truhlicu.
static int interact(Game *game) {
    Location *location = &game->locations[game->currentLocation];
    for (int i = 0; i < LOCATION_MAX_DROPS; i++) {
        const GroundItem *drop = &location->drops[i];
        if (drop->active && drop->x == game->player.x && drop->y == game->player.y) {
            return gamePickupGroundItem(game, i);
        }
    }
    for (int i = 0; i < location->npcCount; i++) {
        int distance = abs(location->npcs[i].x - game->player.x) +
                       abs(location->npcs[i].y - game->player.y);
        if (distance <= 1) {
            dialogueTalk(game, location->npcs[i].role);
            return 0;
        }
    }

    for (int i = 0; i < location->chestCount; i++) {
        int distance = abs(location->chests[i].x - game->player.x) +
                       abs(location->chests[i].y - game->player.y);
        if (distance <= 1) {
            return gameOpenChest(game, i);
        }
    }

    gameMessage(game, "Stand on loot, or next to an NPC/chest, then press E.");
    return 0;
}

// Esc pozastavi hru a otvori menu.
static int pauseMenu(void) {
    const char *choices[] = {"Resume", "Tutorial", "End this game"};
    while (1) {
        int choice = uiMenu("PAUSED", choices, 3, "Leaving ends this game.");
        if (choice <= 0) {
            return 0;
        }
        if (choice == 2) {
            const char *confirm[] = {"Keep playing", "End game"};
            return uiMenu("Return to main menu?", confirm, 2, NULL) == 1;
        }
        uiTutorial();
    }
}

// WASD meni suradnice iba vtedy, ked je cielove policko volne.
static void gameMovePlayer(Game *game, int key) {
    Player *player = &game->player;
    Location *location = &game->locations[game->currentLocation];
    int x = player->x;
    int y = player->y;
    switch (key) {
        case 'w':
            y--;
            break;
        case 's':
            y++;
            break;
        case 'a':
            x--;
            break;
        case 'd':
            x++;
            break;
        default:
            return;
    }
    if (locationBlocked(location, x, y)) {
        return;
    }
    player->x = x;
    player->y = y;
    gameUsePortal(game);
}

// Hlavna herna slucka: precitame klaves, posunieme nepriatelov a vykreslime mapu.
void gameRun(Game *game) {
    unsigned long long nextEnemyTurn = uiNowMilliseconds() + ENEMY_TICK_MS;
    unsigned long long nextMove = 0;
    unsigned long long nextAttack = 0;

    uiClear();
    uiDrawGame(game);

    while (game->player.hp > 0) {
        int key = uiReadKeyTimeout(INPUT_WAIT_MS);
        unsigned long long now = uiNowMilliseconds();

        // Pri zmene velkosti terminalu nenechame nepriatelov utocit.
        if (!uiWindowReady()) {
            nextEnemyTurn = now + ENEMY_TICK_MS;
            continue;
        }

        // Nepriatelia sa hybu nezavisle od klavesov hraca.
        if (now >= nextEnemyTurn) {
            combatEnemiesTurn(game);
            nextEnemyTurn = now + ENEMY_TICK_MS;

            if (game->player.hp <= 0) {
                break;
            }
        } else if (key == -1) {
            continue;
        }

        if (key == 'w' || key == 'a' || key == 's' || key == 'd') {
            if (now >= nextMove) {
                gameMovePlayer(game, key);
                nextMove = now + MOVE_DELAY_MS;
            }
        } else if (key == 'f' || key == '1') {
            if (now >= nextAttack) {
                combatAttack(game, key == '1');
                nextAttack = now + ATTACK_DELAY_MS;
            }
        } else if (key > 0) {
            if (key == 27 && pauseMenu()) {
                return;
            }

            if (key == 'i') {
                uiInventory(game);
            } else if (key == 'q') {
                uiQuests(game);
            } else if (key == 'e') {
                interact(game);
            } else if (key == 'l') {
                uiMessage("Last event", game->message);
            }

            // Cas straveny v menu sa nepocita do tahu nepriatelov.
            if (key == 27 || key == 'i' || key == 'q' ||
                key == 'e' || key == 'l') {
                nextEnemyTurn = uiNowMilliseconds() + ENEMY_TICK_MS;
            }
        }

        gameRefreshQuests(game);
        uiDrawGame(game);
    }

    uiMessage("You have fallen", "Your adventure is over.");
}
