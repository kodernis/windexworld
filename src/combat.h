#ifndef COMBAT_H
#define COMBAT_H

#include "game.h"
int combatFindTarget(const Player *player, const Enemy *enemies, int enemyCount);
int combatAttack(Game *game, int skill);
void combatEnemiesTurn(Game *game);
int combatDamageEnemy(Game *game, int index, int power);
int combatDamagePlayer(Game *game, int power);

#endif
