#include "combat.h"
#include "random.h"
#include <stdlib.h>

// Ak su vedla hraca dvaja nepriatelia, zasiahne slabsieho.
int combatFindTarget(const Player *player, const Enemy *enemies, int enemyCount) {
    int chosen = -1;
    for (int i = 0; i < enemyCount; i++) {
        int dx = abs(player->x - enemies[i].x);
        int dy = abs(player->y - enemies[i].y);
        if (enemies[i].hp > 0 && dx + dy == 1 &&
            (chosen < 0 || enemies[i].hp < enemies[chosen].hp)) {
            chosen = i;
        }
    }

    return chosen;
}

// Ked nepriatel zomrie, hrac dostane zlato, XP a pripadny predmet.
static void combatEnemyDefeated(Game *game, Location *location, Enemy *enemy) {
    game->player.gold += enemy->type->rewardGold;
    int levels = playerAddXP(&game->player, enemy->type->rewardXP);

    if (enemy->type->id == ENEMY_SLIME) {
        game->slimeKills++;
    } else if (enemy->type->id == ENEMY_WARDEN) {
        game->bossKills++;
    }

    const char *lootName = "";
    if (randomBelow(100) < 40) {
        Item loot = itemCreate(itemGetType(itemRollLoot(0)));
        if (locationAddGround(location, loot, enemy->x, enemy->y)) {
            lootName = loot.type->name;
        }
    }
    const char *levelText = levels > 0 ? " Level up!" : "";
    gameMessage(game, "%s defeated. +%d gold, +%d XP.%s %s", enemy->type->name,
                enemy->type->rewardGold, enemy->type->rewardXP, levelText, lootName);
    gameRefreshQuests(game);
}

// Vypocita zranenie nepriatela a ulozi ho pre zobrazenie na obrazovke.
int combatDamageEnemy(Game *game, int index, int power) {
    Location *location = &game->locations[game->currentLocation];

    if (index < 0 || index >= location->enemyCount) {
        return 0;
    }

    Enemy *enemy = &location->enemies[index];
    if (enemy->hp <= 0) {
        return 0;
    }

    int defense = enemy->type->defense;
    int damage = power - defense;

    if (damage < 1) {
        damage = 1;
    }

    if (damage > enemy->hp) {
        damage = enemy->hp;
    }

    enemy->hp -= damage;

    gameMessage(game, "You hit %s: -%d HP (remaining %d).",
                enemy->type->name, damage, enemy->hp);

    if (enemy->hp == 0) {
        combatEnemyDefeated(game, location, enemy);
    }

    return damage;
}

int combatDamagePlayer(Game *game, int power) {
    Player *player = &game->player;
    if (player->hp <= 0) {
        return 0;
    }

    int damage = power - playerDefense(player);
    if (damage < 1) {
        damage = 1;
    }

    if (damage > player->hp) {
        damage = player->hp;
    }

    player->hp -= damage;
    gameMessage(
        game, "Enemy hits you: -%d HP! (%d/%d HP remaining)", damage, player->hp, player->maxHp);
    return damage;
}

int combatAttack(Game *game, int skill) {
    Player *player = &game->player;
    Location *location = &game->locations[game->currentLocation];
    if (player->hp <= 0 || skill < 0 || skill > 1) {
        return 0;
    }
    int target = combatFindTarget(player, location->enemies, location->enemyCount);
    if (target < 0) {
        gameMessage(game, "Move next to an enemy.");
        return 0;
    }
    int power = playerAttack(player);
    if (skill == 1) {
        if (player->mana < 5) {
            gameMessage(game, "Power strike needs 5 MP.");
            return 0;
        }
        player->mana -= 5;
        power += 7;
    }
    combatDamageEnemy(game, target, power);
    return 1;
}
