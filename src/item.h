#ifndef ITEM_H
#define ITEM_H

typedef enum {
    ITEM_WEAPON,
    ITEM_ARMOR,
    ITEM_CONSUMABLE,
    ITEM_QUEST
} ItemCategory;

enum {
    RUST_SWORD,
    IRON_SWORD,
    STEEL_SWORD,
    SHORT_SWORD,
    RUNE_SWORD,
    CLOTH_ARMOR,
    LEATHER_ARMOR,
    CHAIN_ARMOR,
    PLATE_ARMOR,
    RUNE_ARMOR,
    HEALTH_POTION,
    MANA_POTION,
    GREAT_HEALTH,
    GREAT_MANA,
    ELIXIR,
    RELIC,
    ITEM_TYPE_COUNT
};

typedef struct {
    int id;
    const char *name;
    const char *description;
    ItemCategory category;
    int price;
    int maxStack;
    int attack;
    int defense;
    int healHp;
    int restoreMana;
} ItemType;

typedef struct {
    const ItemType *type;
    int quantity;
    int equipped;
} Item;

const ItemType *itemGetType(int id);
Item itemCreate(const ItemType *type);
int itemRollLoot(int fromChest);
int itemSellPrice(const Item *item);

#endif
