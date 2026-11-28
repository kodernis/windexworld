#ifndef TERMINAL_H
#define TERMINAL_H

#include "color.h"

#define UI_RESIZE -2
#define UI_MIN_WIDTH 24
#define UI_MIN_HEIGHT 12

int uiInit(void);
void uiShutdown(void);
void uiClear(void);
void uiMoveCursor(int x, int y);
void uiDrawSymbol(char symbol, Color color);
void uiGetTerminalSize(int *width, int *height);
int uiTerminalResized(void);
int uiWindowReady(void);
int uiReadKey(void);
int uiReadKeyTimeout(int milliseconds);
unsigned long long uiNowMilliseconds(void);
void uiSleep(int milliseconds);
void uiPrintLine(int row, const char *text, Color color);

#endif
