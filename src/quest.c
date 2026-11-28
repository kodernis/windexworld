#include "game.h"
#include <stddef.h>

// Tri ulohy tvoria jeden pribeh. Dalsia sa otvori po odovzdani predoslej.
static const QuestType types[QUEST_COUNT] = {
    {"Slime trouble", "Defeat 3 slimes and report to Emily.", 50, 50},
    {"The lost relic", "Find the relic in a floor 2 chest. Give it to Emily.", 80, 80},
    {"Threat to the town", "Defeat the Ash Warden and report to Emily.", 140, 100}
};

const QuestType *questGetType(int id) {
    if (id < 0 || id >= QUEST_COUNT) {
        return NULL;
    }
    return &types[id];
}

int questGoal(int id) {
    if (id == QUEST_SLIME_TROUBLE) {
        return 3;
    }
    return 1;
}

int questProgress(const Game *game, int id) {
    if (id == QUEST_SLIME_TROUBLE) {
        return game->slimeKills;
    }
    if (id == QUEST_LOST_RELIC) {
        return inventoryCount(&game->player.inventory, RELIC);
    }
    if (id == QUEST_TOWN_THREAT) {
        return game->bossKills;
    }
    return 0;
}

// Aktivna uloha sa oznaci ako pripravena, ked hrac splni jej ciel.
void gameRefreshQuests(Game *game) {
    for (int i = 0; i < QUEST_COUNT; i++) {
        Quest *quest = &game->quests[i];
        if (quest->state != QUEST_ACTIVE && quest->state != QUEST_READY) {
            continue;
        }
        if (questProgress(game, i) >= questGoal(i)) {
            quest->state = QUEST_READY;
        } else {
            quest->state = QUEST_ACTIVE;
        }
    }
}

// Druhu ulohu mozno prijat az po prvej, tretiu az po druhej.
int gameCanAcceptQuest(const Game *game, int id) {
    if (id < 0 || id >= QUEST_COUNT || game->quests[id].state != QUEST_AVAILABLE) {
        return 0;
    }
    if (id > 0 && game->quests[id - 1].state != QUEST_COMPLETED) {
        return 0;
    }
    return 1;
}

int gameAcceptQuest(Game *game, int id) {
    if (!gameCanAcceptQuest(game, id)) {
        return 0;
    }
    game->quests[id].state = QUEST_ACTIVE;
    gameRefreshQuests(game);
    return 1;
}

// Emily prevezme hotovu ulohu a vyplati odmenu.
int gameTurnInQuest(Game *game, int id) {
    if (id < 0 || id >= QUEST_COUNT) {
        return 0;
    }
    gameRefreshQuests(game);
    if (game->quests[id].state != QUEST_READY) {
        return 0;
    }

    if (id == QUEST_LOST_RELIC && !inventoryRemoveById(&game->player.inventory, RELIC, 1)) {
        return 0;
    }

    game->quests[id].state = QUEST_COMPLETED;
    game->player.gold += types[id].gold;
    playerAddXP(&game->player, types[id].xp);

    if (id == QUEST_TOWN_THREAT) {
        game->campaignFinished = 1;
        gameMessage(game, "The Ash Warden is defeated. Windex is safe!");
    } else {
        gameMessage(game, "Quest complete: +%d gold, +%d XP.", types[id].gold, types[id].xp);
    }
    return 1;
}
