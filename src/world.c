#include "world.h"
#include <stdio.h>
#include <string.h>

// Nacita rozmery pevnej ASCII mapy z textoveho suboru.
// Chybny riadok vrati 0, povodna mapa ostane nezmenena.
int worldLoad(World *world, const char *path) {
    FILE *file = fopen(path, "r");
    if (!file) {
        return 0;
    }

    World copy = {0};
    char line[WORLD_WIDTH + 8];
    for (int y = 0; y < WORLD_HEIGHT; y++) {
        if (!fgets(line, sizeof line, file) || strcspn(line, "\r\n") != WORLD_WIDTH) {
            fclose(file);
            return 0;
        }

        for (int x = 0; x < WORLD_WIDTH; x++) {
            if (line[x] != '#' && line[x] != '.' && line[x] != ' ') {
                fclose(file);
                return 0;
            }

            if (line[x] == WALL_SYMBOL) {
                copy.tiles[y][x] = WALL_SYMBOL;
            } else {
                copy.tiles[y][x] = FLOOR_SYMBOL;
            }
        }
    }

    fclose(file);
    *world = copy;
    return 1;
}

int worldCanWalk(const World *world, int x, int y) {
    if (x < 0 || x >= WORLD_WIDTH || y < 0 || y >= WORLD_HEIGHT) {
        return 0;
    }

    if (world->tiles[y][x] == WALL_SYMBOL) {
        return 0;
    }

    return 1;
}
