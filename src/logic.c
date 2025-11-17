#include <string.h>
#include <stdio.h>
#include"C:\Users\Lenovo\Desktop\DS_Course_based_proj\headers\data.h"
#include"C:\Users\Lenovo\Desktop\DS_Course_based_proj\headers\logic.h"
#include <time.h>
#include <stdlib.h>    
typedef struct Interval {
    int start, end;
} Interval;

typedef struct IntervalNode {
    Interval interval;
    int maxEnd;
    struct IntervalNode *left, *right;
} IntervalNode;

typedef struct HistoryNode {
    int userIndex;
    struct HistoryNode *child;
} HistoryNode;

int getSkillMatchScore(int userIndex, char requiredSkill[]) {
    User *u = &users[userIndex];

    // Check if user has the required skill
    for (int i = 0; i < u->skillCount; i++) {
        if (strcmp(u->skills[i], requiredSkill) == 0) {
            return 0;   // Best possible score → has skill
        }
    }

    return 5000;         // Big penalty → does NOT have skill
}

int checkOverlap(Interval a, Interval b) {
    return (a.start <= b.end && b.start <= a.end);
}
IntervalNode* insertInterval(IntervalNode* root, Interval i) {
    if (root == NULL) {
        IntervalNode *temp = malloc(sizeof(IntervalNode));
        temp->interval = i;
        temp->maxEnd = i.end;
        temp->left = temp->right = NULL;
        return temp;
    }

    if (i.start < root->interval.start)
        root->left = insertInterval(root->left, i);
    else
        root->right = insertInterval(root->right, i);

    if (root->maxEnd < i.end)
        root->maxEnd = i.end;

    return root;
}
int hasConflict(IntervalNode *root, Interval i) {
    if (root == NULL)
        return 0;

    if (checkOverlap(root->interval, i))
        return 1;

    if (root->left && root->left->maxEnd >= i.start)
        return hasConflict(root->left, i);

    return hasConflict(root->right, i);
}

int getCurrentDay() {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    return local->tm_yday;  
}

int getTaskDuration(int difficulty) {
    if (difficulty <= 3) return 1;
    if (difficulty <= 6) return 2;
    return 4;   
}

HistoryNode* addDelegation(HistoryNode *root, int userIndex) {
    HistoryNode *node = malloc(sizeof(HistoryNode));
    node->userIndex = userIndex;
    node->child = NULL;

    if (root == NULL)
        return node;

    HistoryNode *curr = root;
    while (curr->child != NULL)
        curr = curr->child;

    curr->child = node;
    return root;
}

int calculateDynamicLoad(User *u) {
    int load = 0;

    // Sum difficulties of all active tasks
    for (int i = 0; i < u->activeTaskCount; i++) {
        int ti = u->activeTasks[i];
        if (ti >= 0) {
            load += tasks[ti].difficulty;
        }
    }

    // Add recent penalty (optional small fairness factor)
    load += u->recentCompletionPenalty;

    return load;
}


int getHybridScore(User *u, Task *t) {
    int score = 0;

    // ---------------------------------------
    // LEVEL 1 — LOAD (dominant factor)
    // Higher load = MUCH worse score
    // ---------------------------------------
    score += u->load * 1000;


    // ---------------------------------------
    // LEVEL 2 — SKILL MATCH (big penalty)
    // ---------------------------------------
    int skillIndex = getSkillIndex(t->requiredSkill);

    int hasSkill = 0;
    // Check if user has this skill
    for (int i = 0; i < u->skillCount; i++) {
        if (strcmp(u->skills[i], t->requiredSkill) == 0) {
            hasSkill = 1;
            break;
        }
    }

    if (hasSkill) {
        score += 0;           // Perfect
    } else {
        score += 5000;        // Big penalty
    }


    // ---------------------------------------
    // LEVEL 3 — GROWTH SCORE (tie breaker)
    // ---------------------------------------
    if (skillIndex >= 0 && skillIndex < 10) {
        score += u->skillUsageCount[skillIndex] * 5;
    }

    return score;
}


void assignTaskAuto(int ti) {

    // -------------------------------------------
    // SAFETY CHECKS
    // -------------------------------------------
    if (userCount == 0) {
        printf("No users available to assign this task.\n");
        return;
    }
    if (ti < 0 || ti >= taskCount) {
        printf("Invalid task index.\n");
        return;
    }

    // -------------------------------------------
    // AUTO-CALCULATE START / END TIME OF THE TASK
    // -------------------------------------------
    int duration = getTaskDuration(tasks[ti].difficulty);

    Interval newInterval;
    newInterval.end   = tasks[ti].deadlineDayOfYear;
    newInterval.start = tasks[ti].deadlineDayOfYear - duration;

    tasks[ti].startTime = newInterval.start;
    tasks[ti].endTime   = newInterval.end;

    // -------------------------------------------
    // UPDATE LOAD FOR ALL USERS (fresh calculation)
    // -------------------------------------------
    for (int i = 0; i < userCount; i++) {
        users[i].load = calculateDynamicLoad(&users[i]);
        if (users[i].scheduleRoot == NULL) {
            users[i].scheduleRoot = NULL; // ensure safe
        }
    }

    int bestIndex = -1;
    int bestScore = 999999999;

    // -------------------------------------------
    // CHECK ALL USERS
    // -------------------------------------------
    for (int i = 0; i < userCount; i++) {

        // 1) CONFLICT CHECK — skip user if conflict
        if (users[i].scheduleRoot != NULL &&
            hasConflict(users[i].scheduleRoot, newInterval)) {

            printf("Skipping %s (schedule conflict).\n", users[i].name);
            continue;
        }

        // 2) HYBRID SCORE CALCULATION
        int score = getHybridScore(&users[i], &tasks[ti]);

        // 3) KEEP LOWEST SCORE
        if (score < bestScore) {
            bestScore = score;
            bestIndex = i;
        }
    }

    // -------------------------------------------
    // IF NO USER FOUND
    // -------------------------------------------
    if (bestIndex == -1) {
        printf("\nNo suitable user found for this task.\n");
        return;
    }

    // -------------------------------------------
    // ASSIGN TASK TO BEST USER
    // -------------------------------------------
    int previousUser = tasks[ti].assignedTo;
    // UPDATE COLLABORATION GRAPH
    if (previousUser != -1 && previousUser != bestIndex) {
        collabGraph.adj[previousUser][bestIndex]++;
}

    tasks[ti].assignedTo = bestIndex;

    users[bestIndex].activeTasks[users[bestIndex].activeTaskCount++] = ti;

    // -------------------------------------------
    // UPDATE GROWTH SCORE (skill usage)
    // -------------------------------------------
    int skillIndex = getSkillIndex(tasks[ti].requiredSkill);
    if (skillIndex >= 0 && skillIndex < 10) {
        users[bestIndex].skillUsageCount[skillIndex]++;
    }

    // -------------------------------------------
    // UPDATE DELEGATION HISTORY TREE
    // -------------------------------------------
    tasks[ti].historyRoot =
        addDelegation(tasks[ti].historyRoot, bestIndex);

    // -------------------------------------------
    // INSERT INTO INTERVAL TREE (schedule)
    // -------------------------------------------
    users[bestIndex].scheduleRoot =
        insertInterval(users[bestIndex].scheduleRoot, newInterval);

    // -------------------------------------------
    // SUCCESS MESSAGE
    // -------------------------------------------
    printf("\nTask '%s' assigned to %s.\n",
           tasks[ti].title, users[bestIndex].name);
}

void analyzeTeam() {
    printf("\nTeam analysis coming soon...\n");
}
void printDelegationHistory(HistoryNode *root) {
    if (root == NULL) {
        printf("  No history.\n");
        return;
    }

    HistoryNode *curr = root;
    while (curr != NULL) {
        printf("  -> User %d\n", curr->userIndex);
        curr = curr->child;
    }
}
int computeUrgency(Task *t) {
    int currentDay = getCurrentDay();

    int timeToDeadline = t->deadlineDayOfYear - currentDay;
    if (timeToDeadline < 0) timeToDeadline = 0;

    // Combined urgency formula
    int urgency = timeToDeadline + t->difficulty + t->waitTime;

    return urgency;
}

void initTaskHeap(TaskHeap *h) {
    h->size = 0;
}

void pushTaskHeap(TaskHeap *h, int taskIndex, int urgency) {
    int i = h->size++;
    h->arr[i].taskIndex = taskIndex;
    h->arr[i].urgency = urgency;

    while (i != 0 && h->arr[(i - 1)/2].urgency > h->arr[i].urgency) {
        TaskNode temp = h->arr[i];
        h->arr[i] = h->arr[(i - 1)/2];
        h->arr[(i - 1)/2] = temp;
        i = (i - 1)/2;
    }
}

TaskNode popTaskHeap(TaskHeap *h) {
    TaskNode root = h->arr[0];
    h->arr[0] = h->arr[--h->size];

    int i = 0;
    while (1) {
        int left = 2*i+1, right = 2*i+2;
        int smallest = i;

        if (left < h->size && h->arr[left].urgency < h->arr[smallest].urgency)
            smallest = left;
        if (right < h->size && h->arr[right].urgency < h->arr[smallest].urgency)
            smallest = right;

        if (smallest == i) break;

        TaskNode temp = h->arr[i];
        h->arr[i] = h->arr[smallest];
        h->arr[smallest] = temp;

        i = smallest;
    }

    return root;
}
void rebuildUrgencyQueue(TaskHeap *heap) {
    initTaskHeap(heap);

    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].assignedTo == -1) {   // only unassigned tasks
            tasks[i].waitTime++;          // increase wait time
            tasks[i].urgency = computeUrgency(&tasks[i]);
            pushTaskHeap(heap, i, tasks[i].urgency);
        }
    }
}
int findMostActiveUser() {
    int best = -1, max = -1;

    for (int i = 0; i < userCount; i++) {
        int activity = 0;
        for (int j = 0; j < userCount; j++)
            activity += collabGraph.adj[i][j];

        if (activity > max) {
            max = activity;
            best = i;
        }
    }
    return best;
}

int findLeastActiveUser() {
    int best = -1, min = 99999;

    for (int i = 0; i < userCount; i++) {
        int activity = 0;
        for (int j = 0; j < userCount; j++)
            activity += collabGraph.adj[i][j];

        if (activity < min) {
            min = activity;
            best = i;
        }
    }
    return best;
}

void findStrongestPair(int *u1, int *u2) {
    int max = -1;

    for (int i = 0; i < userCount; i++) {
        for (int j = 0; j < userCount; j++) {
            if (collabGraph.adj[i][j] > max) {
                max = collabGraph.adj[i][j];
                *u1 = i;
                *u2 = j;
            }
        }
    }
}
int getSkillIndex(char skillName[]) {
    // search if skill already exists
    for(int i = 0; i < skillGraph.skillCount; i++) {
        if(strcmp(skillGraph.skillNames[i], skillName) == 0)
            return i;
    }

    // new skill
    strcpy(skillGraph.skillNames[skillGraph.skillCount], skillName);
    return skillGraph.skillCount++;
}
int convertToDayOfYear(int day, int month, int year) {
    int daysInMonth[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

    // Leap year check
    int leap = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
    if (leap) daysInMonth[2] = 29;

    int total = 0;
    for (int i = 1; i < month; i++)
        total += daysInMonth[i];

    return total + day;
}

