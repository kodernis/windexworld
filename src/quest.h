#ifndef QUEST_H
#define QUEST_H

enum {
    QUEST_SLIME_TROUBLE,
    QUEST_LOST_RELIC,
    QUEST_TOWN_THREAT,
    QUEST_COUNT
};

typedef enum {
    QUEST_AVAILABLE,
    QUEST_ACTIVE,
    QUEST_READY,
    QUEST_COMPLETED
} QuestState;

typedef struct {
    QuestState state;
} Quest;

typedef struct {
    const char *name;
    const char *description;
    int gold;
    int xp;
} QuestType;

struct Game;
const QuestType *questGetType(int id);
int questGoal(int id);
int questProgress(const struct Game *game, int id);

#endif
