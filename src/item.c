#include "item.h"
#include "random.h"
#include <stddef.h>

// Jednotlive predmety: zbrane, brnenie, elixiry a relikvia.
static const ItemType types[ITEM_TYPE_COUNT] = {
    {
        .id = RUST_SWORD,
        .name = "Rusty Sword",
        .description = "A simple blade. No mana needed.",
        .category = ITEM_WEAPON,
        .price = 20,
        .maxStack = 1,
        .attack = 2,
    },
    {
        .id = IRON_SWORD,
        .name = "Iron Sword",
        .description = "A reliable blade for the forest.",
        .category = ITEM_WEAPON,
        .price = 70,
        .maxStack = 1,
        .attack = 5,
    },
    {
        .id = STEEL_SWORD,
        .name = "Steel Sword",
        .description = "A strong weapon against the Warden.",
        .category = ITEM_WEAPON,
        .price = 150,
        .maxStack = 1,
        .attack = 9,
    },
    {
        .id = SHORT_SWORD,
        .name = "Short Sword",
        .description = "A short blade for close combat.",
        .category = ITEM_WEAPON,
        .price = 50,
        .maxStack = 1,
        .attack = 3,
    },
    {
        .id = RUNE_SWORD,
        .name = "Rune Sword",
        .description = "A blade engraved with runes.",
        .category = ITEM_WEAPON,
        .price = 180,
        .maxStack = 1,
        .attack = 10,
    },
    {
        .id = CLOTH_ARMOR,
        .name = "Cloth Tunic",
        .description = "Light clothing with basic protection.",
        .category = ITEM_ARMOR,
        .price = 15,
        .maxStack = 1,
        .defense = 1,
    },
    {
        .id = LEATHER_ARMOR,
        .name = "Leather Armor",
        .description = "Flexible protection for adventurers.",
        .category = ITEM_ARMOR,
        .price = 45,
        .maxStack = 1,
        .defense = 3,
    },
    {
        .id = CHAIN_ARMOR,
        .name = "Chain Armor",
        .description = "Iron rings protect against claws.",
        .category = ITEM_ARMOR,
        .price = 90,
        .maxStack = 1,
        .defense = 5,
    },
    {
        .id = PLATE_ARMOR,
        .name = "Plate Armor",
        .description = "Heavy protection for deep floors.",
        .category = ITEM_ARMOR,
        .price = 160,
        .maxStack = 1,
        .defense = 8,
    },
    {
        .id = RUNE_ARMOR,
        .name = "Rune Armor",
        .description = "Ancient armor with strong protection.",
        .category = ITEM_ARMOR,
        .price = 240,
        .maxStack = 1,
        .defense = 11,
    },
    {
        .id = HEALTH_POTION,
        .name = "Health Potion",
        .description = "Restores 35 HP.",
        .category = ITEM_CONSUMABLE,
        .price = 12,
        .maxStack = 20,
        .healHp = 35,
    },
    {
        .id = MANA_POTION,
        .name = "Mana Potion",
        .description = "Restores 25 mana.",
        .category = ITEM_CONSUMABLE,
        .price = 12,
        .maxStack = 20,
        .restoreMana = 25,
    },
    {
        .id = GREAT_HEALTH,
        .name = "Great Health Potion",
        .description = "Restores 80 HP.",
        .category = ITEM_CONSUMABLE,
        .price = 30,
        .maxStack = 20,
        .healHp = 80,
    },
    {
        .id = GREAT_MANA,
        .name = "Great Mana Potion",
        .description = "Restores 60 mana.",
        .category = ITEM_CONSUMABLE,
        .price = 30,
        .maxStack = 20,
        .restoreMana = 60,
    },
    {
        .id = ELIXIR,
        .name = "Elixir",
        .description = "Restores 60 HP and 40 mana.",
        .category = ITEM_CONSUMABLE,
        .price = 45,
        .maxStack = 20,
        .healHp = 60,
        .restoreMana = 40,
    },
    {
        .id = RELIC,
        .name = "Guild Relic",
        .description = "Bring this ancient relic to Emily.",
        .category = ITEM_QUEST,
        .maxStack = 1,
    }
};

const ItemType *itemGetType(int id) {
    if (id < 0 || id >= ITEM_TYPE_COUNT) {
        return NULL;
    }

    return &types[id];
}

Item itemCreate(const ItemType *type) {
    Item item = {
        .type = type,
        .quantity = 1,
    };
    return item;
}

int itemRollLoot(int fromChest) {
    // Opakovany predmet v zozname ma vacsiu sancu na vypadnutie.
    const int enemyLoot[] = {
        HEALTH_POTION, HEALTH_POTION, MANA_POTION, MANA_POTION,
        GREAT_HEALTH, GREAT_MANA, ELIXIR
    };
    const int chestLoot[] = {
        HEALTH_POTION, MANA_POTION, GREAT_HEALTH, GREAT_MANA, ELIXIR,
        IRON_SWORD, SHORT_SWORD, LEATHER_ARMOR
    };

    if (fromChest) {
        int count = sizeof chestLoot / sizeof chestLoot[0];
        return chestLoot[randomBelow(count)];
    }

    int count = sizeof enemyLoot / sizeof enemyLoot[0];
    return enemyLoot[randomBelow(count)];
}

int itemSellPrice(const Item *item) {
    return item->type->price / 2;
}
