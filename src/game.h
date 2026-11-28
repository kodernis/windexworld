#ifndef GAME_H
#define GAME_H

#include "player.h"
#include "location.h"
#include "quest.h"

typedef struct Game {
    Player player;
    Location locations[LOCATION_COUNT];
    Quest quests[QUEST_COUNT];
    int currentLocation;
    int slimeKills;
    int bossKills;
    int campaignFinished;
    int turn;
    char message[160];
} Game;

// Zaciatok a hlavny cyklus hry.
int gameCreate(Game *game);
void gameRun(Game *game);
void gameMessage(Game *game, const char *format, ...);

// Akcie hraca, obchod a postup v podzemi.
void gameRefreshQuests(Game *game);
int gameCanAcceptQuest(const Game *game, int quest);
int gameAcceptQuest(Game *game, int quest);
int gameTurnInQuest(Game *game, int quest);
int gameUsePortal(Game *game);
int gameBuy(Game *game, int id, int quantity);
int gameSell(Game *game, int slot, int quantity);
int gameOpenChest(Game *game, int index);
int gamePickupGroundItem(Game *game, int index);

#endif
