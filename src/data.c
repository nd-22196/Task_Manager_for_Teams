#include <string.h>
#include"C:\Users\Lenovo\Desktop\DS_Course_based_proj\headers\data.h"
User users[MAX_USERS];
Task tasks[MAX_TASKS];
int userCount = 0;
int taskCount = 0;
CollaborationGraph collabGraph;
SkillGraph skillGraph;
void addUser(User u) {
    users[userCount++] = u;
}
void addTask(Task t) {
    tasks[taskCount++] = t;
}
