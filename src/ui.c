#include <stdio.h>
#include "ui.h"

static void drawTile(const Game *game, int x, int y) {
    const Location *location = &game->locations[game->currentLocation];
    const Player *player = &game->player;
    char symbol = location->world.tiles[y][x];
    Color color = COLOR_WHITE;
    if (symbol == WALL_SYMBOL) {
        color = COLOR_GRAY;
    }

    for (int i = 0; i < location->portalCount; i++) {
        if (location->portals[i].x == x && location->portals[i].y == y) {
            symbol = location->portals[i].symbol;
            color = COLOR_CYAN;
        }
    }

    for (int i = 0; i < LOCATION_MAX_DROPS; i++) {
        if (location->drops[i].active && location->drops[i].x == x && location->drops[i].y == y) {
            symbol = '!';
            color = COLOR_YELLOW;
        }
    }

    for (int i = 0; i < location->chestCount; i++) {
        if (location->chests[i].x == x && location->chests[i].y == y) {
            const Chest *chest = &location->chests[i];
            symbol = 'C';
            if (chest->opened) {
                symbol = 'c';
            }

            color = COLOR_YELLOW;
        }
    }

    for (int i = 0; i < location->npcCount; i++) {
        if (location->npcs[i].x == x && location->npcs[i].y == y) {
            symbol = location->npcs[i].symbol;
            color = COLOR_CYAN;
        }
    }

    for (int i = 0; i < location->enemyCount; i++) {
        const Enemy *enemy = &location->enemies[i];
        if (enemy->hp > 0 && enemy->x == x && enemy->y == y) {
            symbol = enemy->type->symbol;
            color = (Color)enemy->type->color;
        }
    }

    if (player->x == x && player->y == y) {
        symbol = '0';
        color = COLOR_GREEN;
    }

    uiDrawSymbol(symbol, color);
}

static int cameraStart(int position, int visible, int size) {
    int start = position - visible / 2;
    if (start < 0) {
        return 0;
    }
    if (start + visible > size) {
        return size - visible;
    }
    return start;
}

void uiDrawGame(const Game *game) {
    if (!uiWindowReady()) {
        return;
    }
    const Player *player = &game->player;
    int width;
    int height;
    uiGetTerminalSize(&width, &height);
    int missions = 0;
    int nextQuest = -1;
    for (int i = 0; i < QUEST_COUNT; i++) {
        QuestState state = game->quests[i].state;
        if (state == QUEST_ACTIVE || state == QUEST_READY) {
            missions++;
        }
        if (gameCanAcceptQuest(game, i)) {
            nextQuest = i;
        }
    }
    // Ak hrac nema aktivnu ulohu, ukazeme mu aktualny ciel.
    int showHint = missions == 0 && nextQuest >= 0;
    int mapWidth = width - 1;
    if (mapWidth > WORLD_WIDTH) {
        mapWidth = WORLD_WIDTH;
    }
    // Nechame miesto pre statistiky, ulohy, spravu aj ovladanie.
    int mapHeight = height - 6 - missions - showHint;
    if (mapHeight < 1) {
        mapHeight = 1;
    }
    if (mapHeight > WORLD_HEIGHT) {
        mapHeight = WORLD_HEIGHT;
    }
    int left = cameraStart(player->x, mapWidth, WORLD_WIDTH);
    int top = cameraStart(player->y, mapHeight, WORLD_HEIGHT);
    uiPrintLine(0, game->locations[game->currentLocation].name, COLOR_CYAN);
    for (int y = 0; y < mapHeight; y++) {
        uiMoveCursor(0, y + 1);
        for (int x = 0; x < mapWidth; x++) {
            drawTile(game, left + x, top + y);
        }
        printf("\x1b[K");
    }
    char line[160];
    int row = mapHeight + 1;
    snprintf(line, sizeof line, "Lv %d  Gold %d  Atk %d  Armor %d  XP %d/%d",
             player->level, player->gold, playerAttack(player), playerDefense(player),
             player->xp, playerNextXP(player));
    uiPrintLine(row++, line, COLOR_WHITE);
    snprintf(line, sizeof line, "HP %d/%d   MP %d/%d", player->hp, player->maxHp,
             player->mana, player->maxMana);
    uiPrintLine(row++, line, COLOR_GREEN);
    if (showHint) {
        // Kym hrac neprijme ulohu, ukazeme len navstevu Emily.
        uiPrintLine(row++, "Current mission: Talk to Emily in the Guild (G).", COLOR_CYAN);
        uiPrintLine(row++, "Press E next to Emily to accept a quest.", COLOR_YELLOW);
    } else if (game->campaignFinished) {
        uiPrintLine(row++, "All missions complete! Windex is safe.", COLOR_GREEN);
    } else {
        if (missions == 0) {
            uiPrintLine(row++, "Current mission: none", COLOR_CYAN);
        }
    }
    for (int i = 0; i < QUEST_COUNT; i++) {
        QuestState state = game->quests[i].state;
        if (state == QUEST_READY) {
            snprintf(line, sizeof line, "Current mission: %s - ready to turn in",
                     questGetType(i)->name);
            uiPrintLine(row++, line, COLOR_GREEN);
        } else if (state == QUEST_ACTIVE) {
            int goal = questGoal(i);
            snprintf(line, sizeof line, "Current mission: %s  %d/%d",
                     questGetType(i)->name, questProgress(game, i), goal);
            uiPrintLine(row++, line, COLOR_YELLOW);
        }
    }
    if (row < height) {
        uiPrintLine(row++, game->message, COLOR_WHITE);
    }
    if (row < height) {
        uiPrintLine(row, "WASD move  F hit  1 power  E use  I bag  Q quests  Esc menu",
                    COLOR_GRAY);
    }
    printf("\x1b[J");
    fflush(stdout);
}
