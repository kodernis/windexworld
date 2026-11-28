#ifndef LOCATION_H
#define LOCATION_H

#include "world.h"
#include "enemy.h"
#include "inventory.h"
#include "npc.h"

enum {
    LOC_TOWN,
    LOC_GUILD,
    LOC_FORGE,
    LOC_FLOOR1,
    LOC_FLOOR2,
    LOC_FLOOR3,
    LOCATION_COUNT
};

enum {
    CHEST_SUPPLIES,
    CHEST_RELIC
};

#define LOCATION_MAX_ENEMIES 16
#define LOCATION_MAX_PORTALS 4
#define LOCATION_MAX_DROPS 48
#define LOCATION_MAX_CHESTS 3
#define LOCATION_MAX_NPCS 3

typedef struct {
    int x;
    int y;
    int targetLocation;
    int targetX;
    int targetY;
    char symbol;
} Portal;

typedef struct {
    int active;
    int x;
    int y;
    Item item;
} GroundItem;

typedef struct {
    int x;
    int y;
    int kind;
    int opened;
} Chest;

typedef struct {
    const char *name;
    World world;
    Enemy enemies[LOCATION_MAX_ENEMIES];
    int enemyCount;
    Portal portals[LOCATION_MAX_PORTALS];
    int portalCount;
    GroundItem drops[LOCATION_MAX_DROPS];
    Chest chests[LOCATION_MAX_CHESTS];
    int chestCount;
    Npc npcs[LOCATION_MAX_NPCS];
    int npcCount;
} Location;

int locationsCreate(Location *locations);
const Portal *locationFindPortal(const Location *location, int x, int y);
int locationBlocked(const Location *location, int x, int y);
int locationAddGround(Location *location, Item item, int x, int y);
int locationDrop(Location *location, Inventory *inventory, int slot, int quantity, int x, int y);
int locationPickup(Location *location, Inventory *inventory, int index);

#endif
