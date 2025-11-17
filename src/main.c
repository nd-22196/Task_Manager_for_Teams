#include <stdio.h>
#include "C:\Users\Lenovo\Desktop\DS_Course_based_proj\headers\ui.h"
#include "C:\Users\Lenovo\Desktop\DS_Course_based_proj\headers\data.h"

int main() {
    for (int i = 0; i < MAX_USERS; i++)
      for (int j = 0; j < MAX_USERS; j++)
        collabGraph.adj[i][j] = 0;
    skillGraph.skillCount = 0;
    for (int i = 0; i < MAX_USERS; i++)
       for (int j = 0; j < MAX_SKILLS; j++)
         skillGraph.adjUserSkill[i][j] = 0;
 
    while(1) {
        showMenu();
        int ch; 
        scanf("%d", &ch);

        if(ch == 0) break;

        switch(ch) {
            case 1: createUserFlow(); break;
            case 2: createTaskFlow(); break;
            case 3: assignTaskFlow(); break;
            case 4: showUsers(); break;
            case 5: showTasks(); break;
            case 6: teamAnalysisFlow(); break;
            case 7: viewTaskHistoryFlow(); break;
            case 8: viewUrgentTasksFlow(); break;
            case 9: analyzeGroupFlow(); break;
            default: printf("Invalid.\n");
        }
    }
    return 0;

}
