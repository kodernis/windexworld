#include <stddef.h>
#include "game.h"

int gameBuy(Game *game, int id, int quantity) {
    const ItemType *type = itemGetType(id);
    if (!type || type->category == ITEM_QUEST || quantity <= 0 || quantity > type->maxStack) {
        return 0;
    }

    int price = type->price * quantity;
    if (game->player.gold < price) {
        return 0;
    }

    Item item = itemCreate(type);
    item.quantity = quantity;
    if (!inventoryAddItem(&game->player.inventory, item)) {
        return 0;
    }

    game->player.gold -= price;
    return 1;
}

int gameSell(Game *game, int slot, int quantity) {
    Inventory *inventory = &game->player.inventory;
    if (slot < 0 || slot >= inventory->count || quantity <= 0 ||
        quantity > inventory->items[slot].quantity) {
        return 0;
    }

    Item item = inventory->items[slot];
    if (item.equipped || item.type->category == ITEM_QUEST) {
        return 0;
    }

    if (!inventoryRemove(inventory, slot, quantity)) {
        return 0;
    }

    game->player.gold += itemSellPrice(&item) * quantity;
    gameRefreshQuests(game);
    return 1;
}
