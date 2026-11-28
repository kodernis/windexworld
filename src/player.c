#include "player.h"

// Novy hrac na leveli 1 s pociatocnymi predmetmi.
Player playerCreate(void) {
    Player player = {
        .x = 17,
        .y = 10,
        .hp = 100,
        .maxHp = 100,
        .mana = 50,
        .maxMana = 50,
        .attack = 8,
        .defense = 2,
        .level = 1,
        .gold = 60,
    };
    inventoryAdd(&player.inventory, itemGetType(RUST_SWORD));
    player.inventory.items[0].equipped = 1;
    inventoryAdd(&player.inventory, itemGetType(CLOTH_ARMOR));
    player.inventory.items[1].equipped = 1;
    Item potion = itemCreate(itemGetType(HEALTH_POTION));
    potion.quantity = 3;
    inventoryAddItem(&player.inventory, potion);
    potion = itemCreate(itemGetType(MANA_POTION));
    potion.quantity = 2;
    inventoryAddItem(&player.inventory, potion);
    return player;
}

int playerAttack(const Player *player) {
    int result = player->attack;
    for (int i = 0; i < player->inventory.count; i++) {
        const Item *item = &player->inventory.items[i];
        if (item->equipped) {
            result += item->type->attack;
        }
    }

    return result;
}

int playerDefense(const Player *player) {
    int result = player->defense;
    for (int i = 0; i < player->inventory.count; i++) {
        const Item *item = &player->inventory.items[i];
        if (item->equipped) {
            result += item->type->defense;
        }
    }

    return result;
}

int playerEquip(Player *player, int slot) {
    if (slot < 0 || slot >= player->inventory.count) {
        return 0;
    }

    Item *item = &player->inventory.items[slot];
    if (item->type->category != ITEM_WEAPON && item->type->category != ITEM_ARMOR) {
        return 0;
    }

    if (item->equipped) {
        item->equipped = 0;
        return 1;
    }

    for (int i = 0; i < player->inventory.count; i++) {
        if (player->inventory.items[i].type->category == item->type->category) {
            player->inventory.items[i].equipped = 0;
        }
    }

    item->equipped = 1;
    return 1;
}

int playerUseItem(Player *player, int slot) {
    if (slot < 0 || slot >= player->inventory.count) {
        return 0;
    }

    const ItemType *type = player->inventory.items[slot].type;
    if (type->category != ITEM_CONSUMABLE) {
        return 0;
    }

    if ((!type->healHp || player->hp == player->maxHp) &&
        (!type->restoreMana || player->mana == player->maxMana)) {
        return 0;
    }

    if (!inventoryRemove(&player->inventory, slot, 1)) {
        return 0;
    }

    player->hp += type->healHp;
    if (player->hp > player->maxHp) {
        player->hp = player->maxHp;
    }

    player->mana += type->restoreMana;
    if (player->mana > player->maxMana) {
        player->mana = player->maxMana;
    }

    return 1;
}

int playerNextXP(const Player *player) {
    return 30 + player->level * 20;
}

// Po dostatku XP sa zvysi level, maximalne na 10.
int playerAddXP(Player *player, int amount) {
    int gained = 0;
    player->xp += amount;
    while (player->level < 10 && player->xp >= playerNextXP(player)) {
        player->xp -= playerNextXP(player);
        player->level++;
        gained++;
        player->maxHp += 12;
        player->maxMana += 6;
        player->attack += 2;
        player->defense++;
        player->hp = player->maxHp;
        player->mana = player->maxMana;
    }

    if (player->level == 10 && player->xp > 9999) {
        player->xp = 9999;
    }

    return gained;
}
