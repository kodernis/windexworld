#include "ui.h"
#include <stdio.h>
#include <string.h>

// Rozdeli dlhy text na riadky podla sirky terminalu.
// Vracia poziciu, od ktorej sa ma citat nasledujuci riadok.
int uiWrapLine(const char *text, int start, int width, char *line) {
    int count = 0;
    int lastSpace = -1;

    if (width < 1) {
        width = 1;
    }
    if (width > 250) {
        width = 250;
    }

    while (count < width && text[start + count] != '\0' &&
           text[start + count] != '\n') {
        line[count] = text[start + count];
        if (line[count] == ' ') {
            lastSpace = count;
        }
        count++;
    }

    int next = start + count;
    if (text[next] == '\n') {
        next++;
    } else if (text[next] == ' ') {
        while (text[next] == ' ') {
            next++;
        }
    } else if (text[next] != '\0' && lastSpace > 0) {
        count = lastSpace;
        next = start + lastSpace + 1;
    }

    line[count] = '\0';
    return next;
}

// Vypise spravu. Ak je dlha, klaves E zobrazi dalsiu stranu.
void uiMessage(const char *title, const char *text) {
    int start = 0;

    while (1) {
        int width;
        int height;
        uiGetTerminalSize(&width, &height);
        uiClear();
        uiPrintLine(0, title, COLOR_CYAN);

        int next = start;
        int row = 2;
        while (row < height - 3 && text[next]) {
            char line[256];
            next = uiWrapLine(text, next, width - 1, line);
            uiPrintLine(row, line, COLOR_WHITE);
            row++;
        }

        // Pod textom nechame prazdny riadok a vypiseme ovladanie.
        uiPrintLine(row + 1, "E continue / Esc back", COLOR_GRAY);
        int key = uiReadKey();

        if (key == 27 || (key == 'e' && !text[next])) {
            break;
        }
        if (key == 'e') {
            start = next;
        }
    }

    uiClear();
}

// Jednoduche menu: W/S vybera, E potvrdzuje, Esc sa vracia.
int uiMenu(const char *title, const char *const *choices, int count, const char *detail) {
    int selected = 0;

    while (count > 0) {
        int width;
        int height;
        uiGetTerminalSize(&width, &height);

        // Nechame miesto pre ovladanie hned pod polozkami menu.
        int visibleRows = height - 6;
        if (visibleRows < 1) {
            visibleRows = 1;
        }
        int first = selected / visibleRows * visibleRows;

        uiClear();
        uiPrintLine(0, title, COLOR_CYAN);

        int shown = 0;
        for (int i = first; i < first + visibleRows && i < count; i++) {
            Color color = COLOR_WHITE;
            if (i == selected) {
                color = COLOR_YELLOW;
            }
            uiPrintLine(2 + shown, choices[i], color);
            shown++;
        }

        int helpRow = 2 + shown + 1;
        uiPrintLine(helpRow, "W/S select  E OK  Esc back", COLOR_GRAY);
        if (detail != NULL) {
            uiPrintLine(helpRow + 1, "D: details", COLOR_GRAY);
        }

        int key = uiReadKey();
        if (key == 'w') {
            selected = (selected + count - 1) % count;
        } else if (key == 's') {
            selected = (selected + 1) % count;
        } else if (key == 'd' && detail != NULL) {
            uiMessage(title, detail);
        } else if (key == 27) {
            uiClear();
            return -1;
        } else if (key == 'e') {
            uiClear();
            return selected;
        }
    }

    return -1;
}

// Pocet predmetov volime cez W/S, A/D a potvrdime klavesom E.
int uiQuantity(const char *title, int maximum) {
    if (maximum <= 0) {
        return 0;
    }
    if (maximum == 1) {
        return 1;
    }

    int quantity = 1;
    uiClear();

    while (1) {
        if (!uiWindowReady()) {
            if (uiReadKey() == 27) {
                uiClear();
                return 0;
            }
            continue;
        }

        char line[80];
        uiPrintLine(0, title, COLOR_CYAN);
        snprintf(line, sizeof line, "Quantity: %d / %d", quantity, maximum);
        uiPrintLine(2, line, COLOR_WHITE);
        uiPrintLine(4, "W/S: +1 / -1", COLOR_WHITE);
        uiPrintLine(5, "D: all | A: one", COLOR_WHITE);
        uiPrintLine(7, "E confirm | ESC cancel", COLOR_GRAY);

        int key = uiReadKey();
        if (key == 'w' && quantity < maximum) {
            quantity++;
        } else if (key == 's' && quantity > 1) {
            quantity--;
        } else if (key == 'd') {
            quantity = maximum;
        } else if (key == 'a') {
            quantity = 1;
        } else if (key == 'e') {
            uiClear();
            return quantity;
        } else if (key == 27) {
            uiClear();
            return 0;
        }
    }
}

// Nacita text rozhovoru z data/dialogues a zobrazi ho.
void uiTextFile(const char *title, const char *path) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        uiMessage(title, "The text file is missing from data/dialogues.");
        return;
    }

    char text[1800];
    size_t length = fread(text, 1, sizeof text - 1, file);
    text[length] = '\0';
    fclose(file);

    uiMessage(title, text);
}

void uiTutorial(void) {
    uiMessage("Controls", "WASD moves. F attacks an enemy directly beside you. "
              "1 uses 5 MP for a stronger hit. E talks, opens chests or picks up loot. "
              "I opens your bag. Q shows quest details. Esc pauses the game. "
              "Accept three story missions from Emily in G: "
              "3 slimes, a relic on floor 2, and the Ash Warden.");
}

// Vrati cislo vybraneho slotu v inventari, alebo -1 pri zruseni.
int uiSelectItem(const Inventory *inventory, const char *title) {
    if (inventory->count == 0) {
        uiMessage(title, "Your bag is empty.");
        return -1;
    }

    char labels[INVENTORY_CAPACITY][80];
    const char *choices[INVENTORY_CAPACITY];

    for (int i = 0; i < inventory->count; i++) {
        const Item *item = &inventory->items[i];
        const char *equipped = item->equipped ? " [equipped]" : "";
        snprintf(labels[i], sizeof labels[i], "%s x%d%s",
                 item->type->name, item->quantity, equipped);
        choices[i] = labels[i];
    }

    return uiMenu(title, choices, inventory->count, NULL);
}

// Umoznuje vybavit, pouzit alebo polozit predmet na zem.
int uiInventory(Game *game) {
    Player *player = &game->player;
    int slot = uiSelectItem(&player->inventory, "Inventory");
    if (slot < 0) {
        return 0;
    }

    Item *item = &player->inventory.items[slot];
    const char *actions[] = {"Equip / unequip", "Drop"};

    if (item->type->category == ITEM_CONSUMABLE) {
        actions[0] = "Use one";
    } else if (item->type->category == ITEM_QUEST) {
        actions[0] = "Read description";
    }

    int action = uiMenu(item->type->name, actions, 2, item->type->description);

    if (action == 0) {
        if (item->type->category == ITEM_QUEST) {
            uiMessage("Quest item", item->type->description);
        } else if (item->type->category == ITEM_CONSUMABLE) {
            if (playerUseItem(player, slot)) {
                return 1;
            }
            uiMessage("Potion", "Already full.");
        } else {
            return playerEquip(player, slot);
        }
    } else if (action == 1) {
        if (item->equipped) {
            uiMessage("Drop", "Unequip this first.");
            return 0;
        }

        int quantity = uiQuantity("Drop how many?", item->quantity);
        if (quantity > 0 && !locationDrop(
                &game->locations[game->currentLocation], &player->inventory,
                slot, quantity, player->x, player->y)) {
            uiMessage("Drop", "No room on the ground.");
        }
    }

    return 0;
}

void uiQuests(const Game *game) {
    const char *names[QUEST_COUNT];
    int questIds[QUEST_COUNT];
    int count = 0;

    for (int i = 0; i < QUEST_COUNT; i++) {
        if (game->quests[i].state == QUEST_ACTIVE ||
            game->quests[i].state == QUEST_READY) {
            names[count] = questGetType(i)->name;
            questIds[count] = i;
            count++;
        }
    }

    if (count == 0) {
        // Hrac nema aktivnu ulohu. Poradime mu, co ma robit dalej.
        for (int i = 0; i < QUEST_COUNT; i++) {
            if (gameCanAcceptQuest(game, i)) {
                uiMessage("Next mission", "Visit Emily in the Guild (G) to accept the next quest.");
                return;
            }
        }
        uiMessage("Missions", "All three missions are complete. Windex is safe!");
        return;
    }

    int choice = uiMenu("Mission", names, count, NULL);
    if (choice >= 0) {
        uiMessage(names[choice], questGetType(questIds[choice])->description);
    }
}
