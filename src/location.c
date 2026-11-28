#include "location.h"
#include <stddef.h>

static const char *names[LOCATION_COUNT] = {
    "Town square",
    "Emily's guild",
    "Blacksmith",
    "Dungeon / floor 1",
    "Dungeon / floor 2",
    "Dungeon / floor 3"
};

static const char *paths[LOCATION_COUNT] = {
    "data/maps/town.txt",
    "data/maps/guild.txt",
    "data/maps/forge.txt",
    "data/maps/floor1.txt",
    "data/maps/floor2.txt",
    "data/maps/floor3.txt"
};

// Nacita mapu danej lokality zo suboru data/maps/...
static int makeLocation(Location *location, int id) {
    *location = (Location){0};
    location->name = names[id];
    return worldLoad(&location->world, paths[id]);
}

// Prida prechod na inu mapu. Suradnice tx, ty su cielom prechodu.
static void portalAdd(Location *location, int x, int y, int target,
                      int tx, int ty, char symbol) {
    Portal portal = {
        .x = x,
        .y = y,
        .targetLocation = target,
        .targetX = tx,
        .targetY = ty,
        .symbol = symbol,
    };
    location->portals[location->portalCount] = portal;
    location->portalCount++;
}

static void enemyAdd(Location *location, int type, int x, int y) {
    const EnemyType *enemyType = enemyGetType(type);
    Enemy enemy = enemyCreate(enemyType, x, y);
    location->enemies[location->enemyCount] = enemy;
    location->enemyCount++;
}

// Pripravi tri poschodia: steny, portaly, nepriatelov a truhlice.
static int setupDungeon(Location *locations) {
    for (int id = LOC_FLOOR1; id <= LOC_FLOOR3; id++) {
        if (!makeLocation(&locations[id], id)) {
            return 0;
        }
    }

    for (int id = LOC_FLOOR1; id <= LOC_FLOOR3; id++) {
        Location *location = &locations[id];
        portalAdd(location, 1, 3, LOC_TOWN, WORLD_WIDTH - 3, 7, 'O');
        if (id > LOC_FLOOR1) {
            portalAdd(location, 1, 7, id - 1, WORLD_WIDTH - 3, 7, '<');
        }

        if (id < LOC_FLOOR3) {
            portalAdd(location, WORLD_WIDTH - 2, 7, id + 1, 2, 7, '>');
        } else {
            portalAdd(location, WORLD_WIDTH - 2, 7, LOC_TOWN, WORLD_WIDTH - 3, 7, '>');
        }
    }

    enemyAdd(&locations[LOC_FLOOR1], ENEMY_SLIME, 10, 7);
    enemyAdd(&locations[LOC_FLOOR1], ENEMY_SLIME, 23, 4);
    enemyAdd(&locations[LOC_FLOOR1], ENEMY_SLIME, 28, 11);
    enemyAdd(&locations[LOC_FLOOR2], ENEMY_GOBLIN, 10, 6);
    enemyAdd(&locations[LOC_FLOOR2], ENEMY_GOBLIN, 23, 4);
    enemyAdd(&locations[LOC_FLOOR2], ENEMY_WOLF, 26, 10);
    enemyAdd(&locations[LOC_FLOOR2], ENEMY_WOLF, 8, 12);
    enemyAdd(&locations[LOC_FLOOR3], ENEMY_SKELETON, 10, 7);
    enemyAdd(&locations[LOC_FLOOR3], ENEMY_SKELETON, 23, 11);
    enemyAdd(&locations[LOC_FLOOR3], ENEMY_WARDEN, 27, 7);
    locations[LOC_FLOOR1].chests[0] = (Chest){
        .x = 27, .y = 12,
        .kind = CHEST_SUPPLIES,
    };
    locations[LOC_FLOOR2].chests[0] = (Chest){
        .x = 28, .y = 12,
        .kind = CHEST_RELIC,
    };
    locations[LOC_FLOOR3].chests[0] = (Chest){
        .x = 28, .y = 3,
        .kind = CHEST_SUPPLIES,
    };
    for (int id = LOC_FLOOR1; id <= LOC_FLOOR3; id++) {
        locations[id].chestCount = 1;
    }
    return 1;
}

int locationsCreate(Location *locations) {
    for (int id = LOC_TOWN; id <= LOC_FORGE; id++) {
        if (!makeLocation(&locations[id], id)) {
            return 0;
        }
    }

    if (!setupDungeon(locations)) {
        return 0;
    }

    portalAdd(&locations[LOC_TOWN], 10, 2, LOC_GUILD, 17, 12, 'G');
    portalAdd(&locations[LOC_TOWN], 26, 2, LOC_FORGE, 17, 12, 'B');
    portalAdd(&locations[LOC_TOWN], WORLD_WIDTH - 2, 7, LOC_FLOOR1, 2, 7, '>');
    portalAdd(&locations[LOC_GUILD], 17, 13, LOC_TOWN, 10, 3, '<');
    portalAdd(&locations[LOC_FORGE], 17, 13, LOC_TOWN, 26, 3, '<');
    locations[LOC_GUILD].npcs[0] = (Npc){
        .role = NPC_EMILY,
        .x = 18, .y = 6,
        .name = "Emily",
        .symbol = 'E',
    };
    locations[LOC_FORGE].npcs[0] = (Npc){
        .role = NPC_SMITH,
        .x = 18, .y = 6,
        .name = "Borin",
        .symbol = 'B',
    };
    locations[LOC_TOWN].npcs[0] = (Npc){
        .role = NPC_INNKEEPER,
        .x = 6, .y = 10,
        .name = "Innkeeper",
        .symbol = 'T',
    };
    locations[LOC_GUILD].npcCount = 1;
    locations[LOC_FORGE].npcCount = 1;
    locations[LOC_TOWN].npcCount = 1;
    return 1;
}

const Portal *locationFindPortal(const Location *location, int x, int y) {
    for (int i = 0; i < location->portalCount; i++) {
        if (location->portals[i].x == x && location->portals[i].y == y) {
            return &location->portals[i];
        }
    }

    return NULL;
}

int locationBlocked(const Location *location, int x, int y) {
    if (!worldCanWalk(&location->world, x, y)) {
        return 1;
    }

    for (int i = 0; i < location->enemyCount; i++) {
        if (location->enemies[i].hp > 0 && location->enemies[i].x == x &&
            location->enemies[i].y == y) {
            return 1;
        }
    }

    for (int i = 0; i < location->npcCount; i++) {
        if (location->npcs[i].x == x && location->npcs[i].y == y) {
            return 1;
        }
    }

    for (int i = 0; i < location->chestCount; i++) {
        if (location->chests[i].x == x && location->chests[i].y == y) {
            return 1;
        }
    }

    return 0;
}

int locationAddGround(Location *location, Item item, int x, int y) {
    if (!item.type || item.quantity <= 0 || item.quantity > item.type->maxStack ||
        !worldCanWalk(&location->world, x, y)) {
        return 0;
    }

    item.equipped = 0;

    // Skusime predmet spojit s rovnakym stackom na zemi.
    for (int i = 0; i < LOCATION_MAX_DROPS; i++) {
        GroundItem *drop = &location->drops[i];

        if (!drop->active || drop->x != x || drop->y != y) {
            continue;
        }

        if (drop->item.type != item.type) {
            continue;
        }

        if (item.type->maxStack <= 1) {
            continue;
        }

        if (drop->item.quantity + item.quantity > item.type->maxStack) {
            continue;
        }

        drop->item.quantity += item.quantity;
        return 1;
    }

    for (int i = 0; i < LOCATION_MAX_DROPS; i++) {
        if (!location->drops[i].active) {
            location->drops[i] = (GroundItem){
                .active = 1,
                .x = x,
                .y = y,
                .item = item,
            };
            return 1;
        }
    }

    return 0;
}

int locationDrop(Location *location, Inventory *inventory, int slot, int quantity, int x, int y) {
    if (slot < 0 || slot >= inventory->count || quantity <= 0 ||
        quantity > inventory->items[slot].quantity || inventory->items[slot].equipped) {
        return 0;
    }

    Item item = inventory->items[slot];
    item.quantity = quantity;
    if (!locationAddGround(location, item, x, y)) {
        return 0;
    }

    return inventoryRemove(inventory, slot, quantity);
}

int locationPickup(Location *location, Inventory *inventory, int index) {
    if (index < 0 || index >= LOCATION_MAX_DROPS || !location->drops[index].active) {
        return 0;
    }

    if (!inventoryAddItem(inventory, location->drops[index].item)) {
        return 0;
    }

    location->drops[index] = (GroundItem){0};
    return 1;
}

