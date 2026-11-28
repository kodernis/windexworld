#include <stddef.h>
#include "inventory.h"

// Prida predmet do batohu. Rovnake predmety sa najprv spoja do stackov.
// Pouzijeme kopiu, aby sa pri plnom batohu nestratila cast predmetov.
int inventoryAddItem(Inventory *inventory, Item item) {
    if (inventory == NULL || item.type == NULL) {
        return 0;
    }

    if (item.quantity <= 0 || item.quantity > 400 || item.type->maxStack < 1) {
        return 0;
    }

    Inventory updated = *inventory;
    int remaining = item.quantity;
    item.equipped = 0;

    // Rovnake elixiry spojime do jedneho stacku.
    if (item.type->maxStack > 1) {
        for (int i = 0; i < updated.count && remaining > 0; i++) {
            Item *slot = &updated.items[i];

            if (slot->type->id != item.type->id) {
                continue;
            }

            int freeSpace = item.type->maxStack - slot->quantity;
            int toAdd = remaining;

            if (toAdd > freeSpace) {
                toAdd = freeSpace;
            }

            slot->quantity += toAdd;
            remaining -= toAdd;
        }
    }

    // Ak este nieco ostalo, vytvorime nove sloty.
    while (remaining > 0) {
        if (updated.count >= INVENTORY_CAPACITY) {
            return 0;
        }

        int stackSize = item.type->maxStack;
        if (stackSize > remaining) {
            stackSize = remaining;
        }

        item.quantity = stackSize;
        updated.items[updated.count] = item;
        updated.count++;
        remaining -= stackSize;
    }

    *inventory = updated;
    return 1;
}

int inventoryAdd(Inventory *inventory, const ItemType *type) {
    if (type == NULL) {
        return 0;
    }

    return inventoryAddItem(inventory, itemCreate(type));
}

// Zoberie urcity pocet kusov z jedneho slotu.
int inventoryRemove(Inventory *inventory, int slotIndex, int quantity) {
    if (inventory == NULL || quantity <= 0) {
        return 0;
    }

    if (slotIndex < 0 || slotIndex >= inventory->count) {
        return 0;
    }

    Item *slot = &inventory->items[slotIndex];
    if (slot->equipped || quantity > slot->quantity) {
        return 0;
    }

    slot->quantity -= quantity;

    if (slot->quantity == 0) {
        // Posunieme nasledujuce polozky o jednu poziciu dolava.
        for (int i = slotIndex; i < inventory->count - 1; i++) {
            inventory->items[i] = inventory->items[i + 1];
        }

        inventory->count--;
        inventory->items[inventory->count] = (Item){0};
    }

    return 1;
}

int inventoryCount(const Inventory *inventory, int itemId) {
    if (inventory == NULL) {
        return 0;
    }

    int total = 0;

    for (int i = 0; i < inventory->count; i++) {
        const Item *slot = &inventory->items[i];
        if (slot->type->id == itemId) {
            total += slot->quantity;
        }
    }

    return total;
}

// Odstrani predmety podla ID, aj ked su v roznych stackoch.
int inventoryRemoveById(Inventory *inventory, int itemId, int quantity) {
    if (inventory == NULL || quantity <= 0) {
        return 0;
    }

    if (inventoryCount(inventory, itemId) < quantity) {
        return 0;
    }

    Inventory updated = *inventory;
    int remaining = quantity;

    for (int i = updated.count - 1; i >= 0 && remaining > 0; i--) {
        Item *slot = &updated.items[i];
        if (slot->equipped || slot->type->id != itemId) {
            continue;
        }

        int amount = slot->quantity;
        if (amount > remaining) {
            amount = remaining;
        }
        inventoryRemove(&updated, i, amount);
        remaining -= amount;
    }
    if (remaining > 0) {
        return 0;
    }

    *inventory = updated;
    return 1;
}
