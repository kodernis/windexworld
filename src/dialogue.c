#include "dialogue.h"
#include "ui.h"
#include <stdio.h>

// Ukaze ulohy, ktore moze hrac prijat alebo odovzdat.
// turnIn = 0 znamena prijatie, turnIn = 1 odovzdanie ulohy.
static void questMenu(Game *game, int turnIn) {
    const char *names[QUEST_COUNT];
    int questIds[QUEST_COUNT];
    int count = 0;

    gameRefreshQuests(game);

    for (int i = 0; i < QUEST_COUNT; i++) {
        const QuestType *quest = questGetType(i);
        QuestState wantedState = turnIn ? QUEST_READY : QUEST_AVAILABLE;

        if ((turnIn && game->quests[i].state == wantedState) ||
            (!turnIn && gameCanAcceptQuest(game, i))) {
            names[count] = quest->name;
            questIds[count] = i;
            count++;
        }
    }

    if (count == 0) {
        uiMessage("Emily", "No missions here right now.");
        return;
    }

    int choice = uiMenu("Emily - missions", names, count, NULL);
    if (choice < 0) {
        return;
    }

    int questId = questIds[choice];
    const QuestType *quest = questGetType(questId);
    char description[240];
    snprintf(description, sizeof description, "%s Reward: %d gold, %d XP.",
             quest->description, quest->gold, quest->xp);
    uiMessage(quest->name, description);

    const char *actions[] = {turnIn ? "Turn in" : "Accept", "Back"};
    if (uiMenu(quest->name, actions, 2, NULL) != 0) {
        return;
    }

    if (turnIn) {
        int wasFinished = game->campaignFinished;

        if (gameTurnInQuest(game, questId)) {
            uiMessage("Emily", game->message);
        }

        if (!wasFinished && game->campaignFinished) {
            uiMessage("The end", "The Ash Warden is defeated. Windex is safe!");
        }
    } else {
        gameAcceptQuest(game, questId);
    }
}

// Vypise predmety, ktore sa daju kupit u Borina.
static void buyMenu(Game *game) {
    char labels[RELIC][80];
    const char *choices[RELIC];

    for (int id = 0; id < RELIC; id++) {
        const ItemType *item = itemGetType(id);
        snprintf(labels[id], sizeof labels[id], "%s - %d gold", item->name, item->price);
        choices[id] = labels[id];
    }

    int id = uiMenu("Borin - buy", choices, RELIC, NULL);
    if (id < 0) {
        return;
    }

    int quantity = uiQuantity("Buy how many?", itemGetType(id)->maxStack);
    if (quantity > 0 && !gameBuy(game, id, quantity)) {
        uiMessage("Borin", "Check your gold and bag space.");
    }
}

// Hrac vyberie predmet z inventara a potvrdi jeho predaj.
static void sellMenu(Game *game) {
    int slot = uiSelectItem(&game->player.inventory, "Sell an item");
    if (slot < 0) {
        return;
    }

    Item *item = &game->player.inventory.items[slot];
    char question[100];
    snprintf(question, sizeof question, "Sell for %d gold each?", itemSellPrice(item));

    const char *actions[] = {"Sell", "Cancel"};
    if (uiMenu(question, actions, 2, NULL) != 0) {
        return;
    }

    int quantity = uiQuantity("Sell how many?", item->quantity);
    if (quantity > 0 && !gameSell(game, slot, quantity)) {
        uiMessage("Borin", "Cannot sell equipped items or quest items.");
    }
}

// Emily ponuka ulohy a rozprava o meste.
static void emilyTalk(Game *game) {
    const char *choices[] = {
        "Take a quest",
        "Turn in a quest",
        "Tell me about the town",
        "Thank you, Emily",
        "Goodbye"
    };

    int choice = uiMenu("Emily", choices, 5, "Welcome to Windex! How can I help you?");

    if (choice == 0) {
        questMenu(game, 0);
    } else if (choice == 1) {
        questMenu(game, 1);
    } else if (choice == 2) {
        uiTextFile("Emily - the town", "data/dialogues/emily_town.txt");
    } else if (choice == 3) {
        uiTextFile("Emily", "data/dialogues/emily_thanks.txt");
    } else if (choice == 4) {
        uiTextFile("Emily", "data/dialogues/emily_goodbye.txt");
    }
}

// Borin vie iba kupovat a predavat predmety.
static void smithTalk(Game *game) {
    const char *choices[] = {"Buy", "Sell", "Goodbye"};
    int choice = uiMenu("Borin", choices, 3, NULL);

    if (choice == 0) {
        buyMenu(game);
    } else if (choice == 1) {
        sellMenu(game);
    }
}

// Hostinsky obnovi HP a manu alebo poradi cestu.
static void innkeeperTalk(Game *game) {
    const char *choices[] = {
        "Rest - fully restore HP and mana",
        "Ask about the town",
        "Leave"
    };

    int choice = uiMenu("THE INNKEEPER", choices, 3,
                        "The guild pays for a bed for every adventurer. Rest is free.");

    if (choice == 0) {
        game->player.hp = game->player.maxHp;
        game->player.mana = game->player.maxMana;
        gameMessage(game, "Rested at the inn. HP and mana restored.");
    } else if (choice == 1) {
        uiMessage("The innkeeper",
                  "G leads to Emily's guild. B leads to Borin's forge.\n"
                  "The eastern > leads below the town. Speak to Emily before leaving.");
    }
}

// Podla typu NPC otvorime jeho rozhovor.
void dialogueTalk(Game *game, int role) {
    if (role == NPC_EMILY) {
        emilyTalk(game);
    } else if (role == NPC_SMITH) {
        smithTalk(game);
    } else {
        innkeeperTalk(game);
    }

    uiClear();
}
