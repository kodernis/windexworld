#include <stdio.h>
#include "cutscene.h"
#include "ui.h"

static int roadScene(void) {
    int playerX = 6;
    int playerY = 2;
    int carX = 18;
    int roadY = 5;
    uiClear();

    while (1) {
        uiPrintLine(0, "A normal day", COLOR_CYAN);
        for (int row = 2; row <= 7; row++) {
            if (row == 4 || row == 7) {
                uiPrintLine(row, "-----------------------", COLOR_GRAY);
            } else {
                uiPrintLine(row, "", COLOR_GRAY);
            }
        }

        uiMoveCursor(carX, roadY);
        printf("<o_o>");
        uiMoveCursor(playerX, playerY);
        if (playerY == roadY && carX == playerX) {
            uiDrawSymbol('X', COLOR_RED);
            uiPrintLine(8, "CRASH!", COLOR_RED);
            int key = uiReadKeyTimeout(900);
            return key != 27;
        }

        uiDrawSymbol('0', COLOR_GREEN);
        uiPrintLine(10, "E: next  ESC: skip", COLOR_GRAY);
        int key = uiReadKeyTimeout(240);
        if (key == 27) {
            return 0;
        }
        if (key == 'e' || key == ' ') {
            return 1;
        }
        if (key == UI_RESIZE) {
            continue;
        }

        if (playerY < roadY) {
            playerY++;
        }
        carX -= 2;
    }
}

static int goddessScene(void) {
    const char *dialogue[] = {
        "You died. There was still so much you wanted to do.",
        "I felt sorry for you. You were a good person.",
        "So I am giving you one more chance to live.",
        "Complete your mission in this new world. Good luck!"
    };

    int page = 0;
    while (page < 4) {
        int width;
        int height;
        uiGetTerminalSize(&width, &height);
        uiClear();
        uiPrintLine(0, "Paradise", COLOR_CYAN);
        uiMoveCursor(6, 2);
        uiDrawSymbol('0', COLOR_GREEN);
        uiMoveCursor(10, 2);
        uiDrawSymbol('8', COLOR_WHITE);
        uiPrintLine(4, "Goddess:", COLOR_CYAN);

        int start = 0;
        int row = 5;
        while (dialogue[page][start] != '\0' && row < height - 1) {
            char line[256];
            start = uiWrapLine(dialogue[page], start, width - 1, line);
            uiPrintLine(row, line, COLOR_WHITE);
            row++;
        }

        uiPrintLine(height - 1, "E: next  ESC: skip", COLOR_GRAY);
        int key = uiReadKey();
        if (key == 27) {
            return 0;
        }
        if (key == 'e' || key == ' ' || key == 13) {
            page++;
        }
    }
    return 1;
}

// Uvod sa spusti iba pri zacati novej hry.
void cutsceneIntro(void) {
    if (!roadScene()) {
        uiClear();
        return;
    }
    if (!goddessScene()) {
        uiClear();
        return;
    }

    uiClear();
}
