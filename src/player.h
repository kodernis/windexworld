#ifndef PLAYER_H
#define PLAYER_H

#include "inventory.h"
#include "world.h"
#include "enemy.h"

typedef struct {
    int x;
    int y;

    int hp;
    int maxHp;

    int mana;
    int maxMana;

    int attack;
    int defense;

    int level;
    int xp;
    int gold;

    Inventory inventory;

} Player;

Player playerCreate(void);
int playerAttack(const Player *player);
int playerDefense(const Player *player);
int playerEquip(Player *player, int slot);
int playerUseItem(Player *player, int slot);
int playerAddXP(Player *player, int amount);
int playerNextXP(const Player *player);

#endif
