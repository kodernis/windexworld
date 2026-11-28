#ifndef INVENTORY_H
#define INVENTORY_H

#include "item.h"
#define INVENTORY_CAPACITY 20

typedef struct {
    Item items[INVENTORY_CAPACITY];
    int count;
} Inventory;

int inventoryAdd(Inventory *inventory, const ItemType *type);
int inventoryAddItem(Inventory *inventory, Item item);
int inventoryRemove(Inventory *inventory, int slotIndex, int quantity);
int inventoryCount(const Inventory *inventory, int itemId);
int inventoryRemoveById(Inventory *inventory, int itemId, int quantity);

#endif
