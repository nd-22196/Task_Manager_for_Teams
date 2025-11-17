#ifndef LOGIC_H
#define LOGIC_H

#include "data.h"

// ------------------------------------------------------
// FORWARD DECLARATIONS OF STRUCT TYPES
// ------------------------------------------------------
struct HistoryNode;
struct IntervalNode;
struct Interval;

typedef struct HistoryNode HistoryNode;
typedef struct IntervalNode IntervalNode;
typedef struct Interval Interval;

// ------------------------------------------------------
// USER & TASK MANAGEMENT
// ------------------------------------------------------
void addUser(User u);
void addTask(Task t);

// ------------------------------------------------------
// DELEGATION TREE
// ------------------------------------------------------
HistoryNode* addDelegation(HistoryNode *root, int userIndex);
void printDelegationHistory(HistoryNode *root);

// ------------------------------------------------------
// INTERVAL TREE (CONFLICT CHECKING)
// ------------------------------------------------------
int checkOverlap(Interval a, Interval b);
IntervalNode* insertInterval(IntervalNode* root, Interval i);
int hasConflict(IntervalNode *root, Interval i);

// ------------------------------------------------------
// SKILL GRAPH & HYBRID SCORE
// ------------------------------------------------------
int getSkillIndex(char skillName[]);
int getSkillMatchScore(int userIndex, char requiredSkill[]);
int getHybridScore(User *u, Task *t);

// ------------------------------------------------------
// LOAD MANAGEMENT
// ------------------------------------------------------
int calculateDynamicLoad(User *u);

// ------------------------------------------------------
// TASK TIME + URGENCY QUEUE
// ------------------------------------------------------
int getTaskDuration(int difficulty);
int computeUrgency(Task *t);

typedef struct {
    int taskIndex;
    int urgency;
} TaskNode;

typedef struct {
    TaskNode arr[200];
    int size;
} TaskHeap;

void initTaskHeap(TaskHeap *h);
void pushTaskHeap(TaskHeap *h, int taskIndex, int urgency);
TaskNode popTaskHeap(TaskHeap *h);
void rebuildUrgencyQueue(TaskHeap *heap);

// ------------------------------------------------------
// GROUP DYNAMICS ANALYZER
// ------------------------------------------------------
int findMostActiveUser();
int findLeastActiveUser();
void findStrongestPair(int *u1, int *u2);
void analyzeTeam();   // if implemented
int convertToDayOfYear(int day, int month, int year);


// ------------------------------------------------------
// ASSIGNMENT ENGINE
// ------------------------------------------------------
void assignTaskAuto(int taskIndex);

#endif
