#include "terminal.h"
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

static HANDLE consoleOutput;
static DWORD originalMode;
static int terminalActive = 0;
static int previousWidth = 0;
static int previousHeight = 0;

int uiInit(void) {
    consoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    if (!GetConsoleMode(consoleOutput, &originalMode)) {
        return 0;
    }

    // Windows musi povolit ANSI prikazy pre farby a pohyb kurzora.
    DWORD mode = originalMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    if (!SetConsoleMode(consoleOutput, mode)) {
        return 0;
    }

    setvbuf(stdout, NULL, _IOFBF, 16384);
    terminalActive = 1;
    // Pouzijeme hernu obrazovku.
    // Zakazeme prekladanie kolieska mysi na sipky v hernej obrazovke.
    printf("\x1b[?1049h\x1b[?1007l\x1b[?25l");
    uiClear();
    fflush(stdout);
    atexit(uiShutdown);
    return 1;
}

void uiShutdown(void) {
    if (!terminalActive) {
        return;
    }

    printf("\x1b[0m\x1b[?25h\x1b[?1007h\x1b[?1049l");
    fflush(stdout);
    SetConsoleMode(consoleOutput, originalMode);
    terminalActive = 0;
}

void uiClear(void) {
    printf("\x1b[2J\x1b[H");
}

void uiMoveCursor(int x, int y) {
    // Pole pocitame od 0, ale terminal pocita riadky a stlpce od 1.
    printf("\x1b[%d;%dH", y + 1, x + 1);
}

void uiDrawSymbol(char symbol, Color color) {
    printf("\x1b[%dm%c\x1b[0m", color, symbol);
}

void uiGetTerminalSize(int *width, int *height) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    *width = 80;
    *height = 25;
    if (GetConsoleScreenBufferInfo(output, &info)) {
        *width = info.srWindow.Right - info.srWindow.Left + 1;
        *height = info.srWindow.Bottom - info.srWindow.Top + 1;
    }
}

int uiTerminalResized(void) {
    int width;
    int height;
    uiGetTerminalSize(&width, &height);
    if (width == previousWidth && height == previousHeight) {
        return 0;
    }

    previousWidth = width;
    previousHeight = height;
    return 1;
}

void uiPrintLine(int row, const char *text, Color color) {
    int width;
    int height;
    uiGetTerminalSize(&width, &height);
    if (row < 0 || row >= height || width < 2) {
        return;
    }

    uiMoveCursor(0, row);
    // Posledny stlpec nechame volny, aby terminal neposunul cely obraz dole.
    printf("\x1b[%dm%.*s\x1b[0m\x1b[K", color, width - 1, text);
}

int uiWindowReady(void) {
    int width;
    int height;
    uiGetTerminalSize(&width, &height);
    if (width >= UI_MIN_WIDTH && height >= UI_MIN_HEIGHT) {
        return 1;
    }

    uiPrintLine(0, "PAUSED: small window", COLOR_YELLOW);
    uiPrintLine(1, "Need 24 x 12 cells.", COLOR_WHITE);
    uiPrintLine(2, "Enlarge window or", COLOR_WHITE);
    uiPrintLine(3, "Ctrl + minus: smaller font.", COLOR_WHITE);
    fflush(stdout);
    return 0;
}

unsigned long long uiNowMilliseconds(void) {
    return GetTickCount64();
}

void uiSleep(int milliseconds) {
    Sleep((DWORD)milliseconds);
}

static int readWindowsKey(void) {
    int key = _getch();
    if (key == 0 || key == 224) {
        // Smerove sipky (aj udalosti z kolieska mysi) ignorujeme.
        // Druhe volanie odoberie zvysok specialnej klavesy z fronty.
        _getch();
        return 0;
    }

    if (key >= 'A' && key <= 'Z') {
        key += 'a' - 'A';
    }

    return key;
}

int uiReadKeyTimeout(int milliseconds) {
    fflush(stdout);
    int waited = 0;
    while (1) {
        if (uiTerminalResized()) {
            uiClear();
            return UI_RESIZE;
        }

        if (_kbhit()) {
            return readWindowsKey();
        }

        if (milliseconds >= 0 && waited >= milliseconds) {
            return -1;
        }

        uiSleep(10);
        waited += 10;
    }
}

int uiReadKey(void) {
    return uiReadKeyTimeout(-1);
}
