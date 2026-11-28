#include "game.h"
#include "cutscene.h"
#include "ui.h"
#include <direct.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

// Aby hra nasla data/maps aj pri spusteni z ineho priecinka.
static void useGameDirectory(void) {
    char path[1024];
    DWORD length = GetModuleFileNameA(NULL, path, sizeof path);
    if (!length || length >= sizeof path) {
        return;
    }

    char *slash = strrchr(path, '\\');
    if (slash) {
        *slash = '\0';
        _chdir(path);
    }
}

// Najprv pripravime hru a terminal, potom otvorime hlavne menu.
int main(void) {
    useGameDirectory();
    if (!uiInit()) {
        fprintf(stderr, "Run this game in Windows Terminal or an ANSI-compatible terminal.\n");
        return 1;
    }

    const char *choices[] = {"New game", "Tutorial", "Exit"};
    while (1) {
        int choice = uiMenu("WINDEX WORLD", choices, 3, NULL);
        if (choice < 0 || choice == 2) {
            break;
        }
        if (choice == 1) {
            uiTutorial();
            continue;
        }

        Game game;
        if (!gameCreate(&game)) {
            uiMessage("Missing maps", "Keep the data folder beside the game.");
            break;
        }
        cutsceneIntro();
        gameRun(&game);
    }
    uiShutdown();
    return 0;
}
