#ifndef NPC_H
#define NPC_H

enum {
    NPC_EMILY,
    NPC_SMITH,
    NPC_INNKEEPER
};

// NPC potrebuje len typ, polohu, meno a znak na mape.
typedef struct {
    int role;
    int x;
    int y;
    const char *name;
    char symbol;
} Npc;

#endif
