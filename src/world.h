#ifndef WORLD_H
#define WORLD_H
#define WORLD_WIDTH 46
#define WORLD_HEIGHT 16
#define WALL_SYMBOL '#'
#define FLOOR_SYMBOL ' '
#define PORTAL_SYMBOL '>'

typedef struct {
    char tiles[WORLD_HEIGHT][WORLD_WIDTH];
} World;

int worldLoad(World *world, const char *path);
int worldCanWalk(const World *world, int x, int y);

#endif
