#ifndef UI_H
#define UI_H

#include "game.h"
#include "color.h"
#include "terminal.h"

void uiDrawGame(const Game *game);
int uiWrapLine(const char *text, int start, int width, char *line);
int uiMenu(const char *title, const char *const *choices, int count, const char *detail);
int uiQuantity(const char *title, int maximum);
void uiMessage(const char *title, const char *text);
void uiTextFile(const char *title, const char *path);
void uiTutorial(void);
int uiSelectItem(const Inventory *bag, const char *title);
int uiInventory(Game *game);
void uiQuests(const Game *game);

#endif
