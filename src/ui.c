#include <stdio.h>
#include <string.h>
#include "C:\Users\Lenovo\Desktop\DS_Course_based_proj\headers\data.h"
#include "C:\Users\Lenovo\Desktop\DS_Course_based_proj\headers\logic.h"
#include "C:\Users\Lenovo\Desktop\DS_Course_based_proj\headers\ui.h"

void showMenu() {
    printf("\n   TASK SYSTEM   \n");
    printf("1. Add User\n");
    printf("2. Add Task\n");
    printf("3. Auto Assign Task\n");
    printf("4. View Users\n");
    printf("5. View Tasks\n");
    printf("6. Team Analysis\n");
    printf("7. View Task Delegation History\n");
    printf("8. View Urgent Tasks\n");
    printf("9. Group Dynamics Analyzer\n");
    printf("0. Exit\n");
    printf("Choice: ");
}

void showUsers() {
    printf("\n   Users   \n");
    for(int i=0;i<userCount;i++)
        printf("%d) %s (Load: %d)\n", i, users[i].name, users[i].load);
}

void showTasks() {
    printf("\n   Tasks   \n");
    for(int i = 0; i < taskCount; i++) {
        char assignedStr[64];
        if (tasks[i].assignedTo >= 0 && tasks[i].assignedTo < userCount)
            snprintf(assignedStr, sizeof(assignedStr), "%s", users[tasks[i].assignedTo].name);
        else
            snprintf(assignedStr, sizeof(assignedStr), "unassigned");

        printf("%d) %s (Skill: %s, Assigned: %s)\n",
               i, tasks[i].title, tasks[i].requiredSkill, assignedStr);
    }
}


void createUserFlow() {
    User u;
    printf("User name: ");
    scanf("%s", u.name);
    printf("Initial load: ");
    scanf("%d", &u.load);
    printf("Number of skills: ");
    scanf("%d", &u.skillCount);
    // Initialize skill usage counters
    for (int i = 0; i < 10; i++)
        u.skillUsageCount[i] = 0;
    // Read skills
    for (int i = 0; i < u.skillCount; i++) {
        printf("Skill %d: ", i + 1);
        scanf("%s", u.skills[i]);
       int skillIndex = getSkillIndex(u.skills[i]); 
       skillGraph.adjUserSkill[userCount][skillIndex] = 1;

    }
    // Initialize dynamic load fields
    u.activeTaskCount = 0;
    u.recentCompletionPenalty = 0;
    for (int i = 0; i < 20; i++)
        u.activeTasks[i] = -1;
    u.scheduleRoot = NULL;
    addUser(u);
}
void viewUrgentTasksFlow() {
    TaskHeap heap;
    rebuildUrgencyQueue(&heap);

    if (heap.size == 0) {
        printf("\nNo unassigned tasks.\n");
        return;
    }

    printf("\nMost urgent tasks:\n");
    int limit = heap.size < 5 ? heap.size : 5;

    for (int i = 0; i < limit; i++) {
        if (heap.size == 0) break;     // safety
        TaskNode n = popTaskHeap(&heap);
        if (n.taskIndex >= 0 && n.taskIndex < taskCount)
            printf("%d) %s (Urgency = %d)\n",
                   n.taskIndex,
                   tasks[n.taskIndex].title,
                   n.urgency);
    }
}



void createTaskFlow() {
    Task t;

    printf("Task title: ");
    scanf("%s", t.title);

    printf("Required skill: ");
    scanf("%s", t.requiredSkill);

    // READ DEADLINE AS REAL DATE
    printf("Deadline (DD MM YYYY): ");
    scanf("%d %d %d", &t.deadlineDay, &t.deadlineMonth, &t.deadlineYear);

    // Convert to day-of-year for internal use
    t.deadlineDayOfYear = convertToDayOfYear(t.deadlineDay, t.deadlineMonth, t.deadlineYear);

    // READ DIFFICULTY
    printf("Difficulty (1-10): ");
    scanf("%d", &t.difficulty);

    // AUTO-GENERATE START/END TIME
    int duration = getTaskDuration(t.difficulty);

    t.endTime = t.deadlineDayOfYear;
    t.startTime = t.deadlineDayOfYear - duration;

    // INITIALIZE OTHER FIELDS
    t.waitTime = 0;
    t.urgency = 0;
    t.assignedTo = -1;
    t.historyRoot = NULL;

    // ADD TASK TO SYSTEM
    addTask(t);

    printf("\nTask created successfully.\n");
}


void assignTaskFlow() {
    if (taskCount == 0) {
        printf("\nNo tasks available.\n");
        return;
    }

    showTasks();

    printf("Select task index: ");
    int ti;
    if (scanf("%d", &ti) != 1) {
        // clear bad input
        int c; while ((c = getchar()) != '\n' && c != EOF) {}
        printf("Invalid input.\n");
        return;
    }

    if (ti < 0 || ti >= taskCount) {
        printf("Invalid task index!\n");
        return;
    }

    assignTaskAuto(ti);

    if (tasks[ti].assignedTo != -1 && tasks[ti].assignedTo < userCount) {
        printf("Assigned to: %s\n", users[tasks[ti].assignedTo].name);
    } else {
        printf("Task could not be assigned.\n");
    }
}

void viewTaskHistoryFlow() {
    if (taskCount == 0) {
        printf("\nNo tasks available.\n");
        return;
    }

    showTasks();
    printf("Select task index: ");
    int ti;
    if (scanf("%d", &ti) != 1) {
        int c; while ((c = getchar()) != '\n' && c != EOF) {}
        printf("Invalid input.\n");
        return;
    }

    if (ti < 0 || ti >= taskCount) {
        printf("Invalid task index!\n");
        return;
    }

    printf("\nDelegation History for Task '%s':\n", tasks[ti].title);
    printDelegationHistory(tasks[ti].historyRoot);
}

void teamAnalysisFlow() {
    analyzeTeam();
}
void analyzeGroupFlow() {
    printf("\n--- GROUP DYNAMICS ANALYSIS ---\n");

    int most = findMostActiveUser();
    int least = findLeastActiveUser();
    int u1, u2;
    findStrongestPair(&u1, &u2);

    printf("Most Active User: %s\n", users[most].name);
    printf("Least Active User: %s\n", users[least].name);
    printf("Strongest Collaboration Pair: %s -> %s (%d interactions)\n",
           users[u1].name, users[u2].name,
           collabGraph.adj[u1][u2]);
}

