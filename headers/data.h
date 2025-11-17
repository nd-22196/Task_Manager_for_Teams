#ifndef DATA_H
#define DATA_H
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX_NAME 100
#define MAX_USERS 50
#define MAX_TASKS 200
#define MAX_SKILLS 50
struct HistoryNode;
struct IntervalNode;
struct Interval;
typedef struct HistoryNode HistoryNode;
typedef struct IntervalNode IntervalNode;
typedef struct Interval Interval;
typedef struct {
    char name[MAX_NAME];
    int load;
    int activeTasks[20];
    int activeTaskCount;
    int recentCompletionPenalty;
    IntervalNode *scheduleRoot;     
    int skillCount;
    char skills[10][MAX_NAME];
    int skillUsageCount[10];
} User;
typedef struct {
    char title[MAX_NAME];
    char requiredSkill[MAX_NAME];
    int deadlineDay;
    int deadlineMonth;
    int deadlineYear;
    int deadlineDayOfYear;   // auto-calculated
    int difficulty;
    int startTime;
    int endTime;
    int assignedTo;
    int waitTime;
    int urgency;
    HistoryNode *historyRoot;     
} Task;
typedef struct {
    int adj[MAX_USERS][MAX_USERS];
} CollaborationGraph;
extern CollaborationGraph collabGraph;
typedef struct {
    int adjUserSkill[MAX_USERS][MAX_SKILLS];
    char skillNames[MAX_SKILLS][MAX_NAME];
    int skillCount;
} SkillGraph;
extern SkillGraph skillGraph;
extern User users[MAX_USERS];
extern int userCount;

extern Task tasks[MAX_TASKS];
extern int taskCount;
#endif
