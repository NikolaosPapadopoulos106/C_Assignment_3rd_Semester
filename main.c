//ΑΝΑΣΤΑΣΙΟΣ ΚΟΝΤΟΣ 3212024099
//ΝΙΚΟΛΑΟΣ ΠΑΠΑΔΟΠΟΥΛΟΣ 3212024171

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "defs.h"

int main(){
    UndoStack undo;
    undo.top = -1;
    TaskList* list = createTaskList();
    Date today = getCurrentDate();
    int option = 1;
    while (option != 0){
        today = getCurrentDate();
        checkOverdueTasks(list);
        printf("\n");
        printf("\n");
        printf ("Διαχείριση εργασιών [Σήμερα: %02d/%02d/%04d]\n",  today.day, today.month, today.year);
        printf("1.Ολοκλήρωση τρέχουσας εργασίας\n");
        printf("2.Επόμενη εργασία\n");
        printf("3.Προηγούμενη εργασία\n");
        printf("4.Αναίρεση τελευταίας εργασίας (Undo)\n");
        printf("5.Μετάβαση σε θέση\n");
        printf("6.Προβολή εργασιών\n");
        printf("7.Προσθήκη εργασίας\n");
        printf("8.Διαγραφή εργασίας\n");
        printf("9.Αναζήτηση εργασίας\n");
        printf("10.Προβολή ιστορικού αναίρεσης\n");
        printf("11.Εκκαθάριση ιστορικού αναίρεσης\n");
        printf("12.Προβολή εκπρόθεσμων εργασιών\n");
        printf("13.Ανανέωση προθεσμίας τρέχουσας εργασίας\n");
        printf("14.Διαγραφή όλων των εκπρόθεσμων εργασιών\n");
        printf("15.Στατιστικά\n");
        printf("16.Φόρτωση απο αρχείο\n");
        printf("17.Αποθήκευση σε αρχείο\n");
        printf("0.Έξοδος\n");
        printf("Εισάγετε επιλογή: ");
        if (scanf("%d", &option) != 1){
            printf("Εσφαλμένη επιλογή, ξαναδοκιμάστε\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF){}
                option = -1;
                continue;
        }

        while (option <0 || option > 17){ 
            printf("Εσφαλμένη επιλογή, ξαναδοκιμάστε\n");
            printf("Εισάγετε επιλογή: ");
            if (scanf("%d", &option) !=1){
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF){}
                option = -1;
            }
        }
        
        switch (option)
        { 
            case 0 :
                printf("Τερματισμός προγράμματος\nΚαλή Συνέχεια!!!\n");
                freeTaskList(list);
                list = NULL;
                return 0;
        
            case 1 :{
                if(list == NULL || list->current == NULL){
                    printf("No current task to complete.\n");
                    break;
                }
                int pos = 0;
                for(Node* it = list->head; it != NULL && it != list->current; it = it->next){
                    pos++;
                }
                Task completed_copy = list->current->task;
                snprintf(completed_copy.status, sizeof(completed_copy.status), "COMPLETED");

                pushUndo(&undo, completed_copy, "COMPLETE", pos);
                Node* target = list->current;
                Node* next_curr = (target->next != NULL) ? target->next : target->prev;

                if(target->prev != NULL){
                    target->prev->next = target -> next;
                }
                else{
                    list->head = target->next;
                }
                if(target->next != NULL){
                    target->next->prev = target->prev;
                }
                else{
                    list->tail = target->prev;
                }
                free(target);
                list->size--;
                list->current = next_curr;
                printf("Task \"%s\" completed and removed from active list.\n",completed_copy.title);
                break;
            }
                
            case 2 :{
                if(list == NULL || list->current == NULL){
                    printf("No tasks in list.\n");
                    break;
                }

                if(list->current->next == NULL){
                    printf("Already on the last task.\n");
                    break;
                }
                nextTask(list);
                break;
            }
                
            case 3 :{
                if(list == NULL || list->current == NULL){
                    printf("No tasks in list.\n");
                    break;
                }
                previousTask(list);
                break;
            }
            case 4 :{
                if(list == NULL){
                    printf("Task list is not initialized.\n");
                    break;
                }
                undoLastAction(list, &undo);
                break;
            }
            case 5 :{
                if(list == NULL || list->head == NULL || list->size <=0){
                    printf("Task list is empty.\n");
                    break;
                }
                int pos = 0;
                printf("Enter position (1-%d): ", list->size);
                if(scanf("%d", &pos) !=1 || pos < 1 || pos > list->size){
                    printf("Invalid input.\n");
                    int ch;
                    while((ch = getchar()) != '\n' && ch != EOF){}
                    break;
                }
                goToTask(list,pos - 1);
                if(list->current != NULL){
                    printf("Moved to position %d: \"%s\".\n", pos, list->current->task.title);
                }
                break;
            }
            case 6 :{
                if(list == NULL || list->head == NULL || list->size == 0){
                    printf("No tasks in the list.\n");
                    break;
                }
                displayTasks(list);
                break;
            }
            case 7 :{
                if(list == NULL){
                    printf("Task list is not initialized.\n");
                    break;
                }
                Task t;
                memset(&t, 0, sizeof(t));

                printf("Title: ");
                if(scanf(" %49[^\n]", t.title)!= 1){
                    printf("Invalid Title. \n");
                    int ch;
                    while((ch = getchar()) != '\n' && ch != EOF) {}
                    break;
                }
                int duplicate = 0;
                for (Node* curr = list->head; curr != NULL; curr = curr->next){
                    if (strcmp(curr->task.title, t.title) == 0){
                        duplicate = 1;
                        break;
                    }
                }
                if(duplicate){
                    printf("Error: A task with title \"%s\" already exists.\n", t.title);
                    break;
                }

                printf("Priority (1=High, 2=Medium, 3=Low): ");
                if(scanf("%d", &t.priority) != 1 || t.priority <1 || t.priority >3){
                    printf("Invalid priority.\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF){}
                    break;
                }

                printf("Estimated duration (minutes): ");
                if(scanf("%d", &t.duration) != 1 || t.duration < 0){
                    printf("Invalid duration.\n");
                    int ch;
                    while((ch = getchar()) != '\n' && ch != EOF){}
                    break;
                }

                char date_str[16];
                printf("Deadline (DD/MM/YYYY): ");
                if(scanf("%15s", date_str) != 1 || 
                sscanf(date_str, "%d/%d/%d", &t.deadline.day, &t.deadline.month, &t.deadline.year) != 3||
                !isDateValid(t.deadline.day, t.deadline.month, t.deadline.year)){
                    printf("Invalid date.\n");
                    break;
                }
              
                snprintf(t.status, sizeof(t.status), "PENDING");
                int max_id = 0;
                for (Node* curr = list->head; curr != NULL; curr = curr->next){
                    if(curr->task.id > max_id){
                        max_id = curr->task.id;
                    }
                }
                t.id = max_id +1;
                snprintf(t.status, sizeof(t.status), "PENDING");
                
                int mode = 0;
                printf("Where to add?\n1. End of list\n2. Specific position\nChoice: ");
                if(scanf("%d", &mode) != 1){
                    printf("Invalid choice.\n");
                    int ch;
                    while((ch = getchar()) != '\n' && ch != EOF){}
                    break;
                }

            if(mode == 1) {
                addTask(list, t);
                printf("Task #%d \'%s\' added at the end.\n", t.id, t.title);
            }
            else if (mode == 2){
                int pos = 0;
                printf("Enter position(1-%d): ", list->size +1);
                if(scanf("%d", &pos) != 1 || pos<1 || pos>list->size +1){
                    printf("Invalid position.\n");
                    int ch;
                    while((ch = getchar()) != '\n' && ch != EOF){}
                    break;
            }
            addTaskAt(list,t,pos - 1);
            printf("Task #%d \"%s\" added at position %d.\n", t.id, t.title, pos);
            
           
            }
             else{
                printf("Invalid submenu choice.\n");
            }
            
            break;}
            
            case 8 :{
                if(list == NULL || list->head == NULL || list->size <= 0){
                    printf("Task list is empty.\n");
                    break;
                }

                int pos = 0;
                printf("Enter position to delete (1-%d): ", list->size);
                if(scanf("%d", &pos) !=1){
                    printf("Invalid input.\n");
                    int ch;
                    while((ch = getchar()) != '\n' && ch!= EOF){}
                    break;
                }
                if (pos<1 || pos>list->size){
                    printf("Invalid position. Must be between 1 and %d.\n", list->size);
                    break;
                }
                Node* target = list->head;
                for (int i = 1; i<pos && target != NULL; i++){
                    target = target ->next;
                }
                if(target == NULL){
                    printf("Could not find task at position %d.\n", pos);
                    break;
                }
                Task deleted_copy = target->task;
                deleteTask(list, pos - 1, &undo);
                printf("Task #%d \"%s\" deleted from position %d. \n", deleted_copy.id, deleted_copy.title, pos);
                break;
            }
            case 9 :{
                if(list == NULL || list->head == NULL){
                    printf("Task list is empty.\n");
                    break;
                }
                int mode = 0;
                printf("Search by: \n1. Title\n2. Priority (1-3)\nChoice: ");
                if (scanf("%d", &mode) != 1){
                    printf("Invalid choice. \n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF){}
                    break;
                }
                if(mode == 1){
                    char query[50];
                    printf("Enter title: ");
                    if(scanf(" %49[^\n]", query) !=1){
                        printf("Invalid title");
                        int ch;
                        while ((ch = getchar()) != '\n' && ch != EOF){}
                        break;
                    }
                     Node* found = searchByTitle(list, query);
                     if (found == NULL){
                        printf("Task \"%s\" not found.\n", query);
                     }
                     else {
                        const Task* t = &found->task;
                        printf("Found [ID %d] %s | Priority: %d | Duration: %d min | Deadline: %02d/%02d/%04d | Status: %s\n",
                        t->id, t->title, t->priority, t->duration,
                        t->deadline.day, t->deadline.month, t->deadline.year, t->status);
                    }
                }
                     else if (mode == 2) {
                        int prio = 0;
                        printf("Enter priority (1-3): ");
                        if (scanf("%d", &prio) != 1 || prio < 1 || prio > 3) {
                          printf("Invalid priority.\n");
                          int ch;
                         while ((ch = getchar()) != '\n' && ch != EOF) {}
                         break;
                     }

                searchByPriority(list, prio);
                } else {
                     printf("Invalid search option.\n");
                 }
             break;
            }
                
            case 10 :{
                displayUndoHistory(&undo);
                break;
            }
            case 11 :{
                clearUndoHistory(&undo);
                printf("Undo history cleared.\n");
                break;
            }
                
            case 12 :{
                displayOverdueTasks(list);
                break;
            }
            case 13 :{
                if (list==NULL || list->current==NULL){
                    printf("No current task to renew.\n");
                    break;
                }
                char date_str[16];
                int d=0, m=0, y=0;
                printf("Current task: \"%s\" (Deadline: %02d/%02d/%04d)",
                list->current->task.title,
                list->current->task.deadline.day,
                list->current->task.deadline.month,
                list->current->task.deadline.year);
                printf("Enter new deadline (DD/MM/YYYY): ");
                if(scanf("%15s", date_str) != 1 || sscanf(date_str, "%d/%d/%d", &d,&m,&y) != 3 ||
                !isDateValid(d,m,y)){
                    printf("Invalid date format or calendar date.\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    break;
                }

                Date new_deadline = {d,m,y};
                Date today = getCurrentDate();

                if(isDateAfter(today,new_deadline)){
                    printf("Error: New deadline cannot be earlier than today (%02d/%02d/%04d).\n",
                    today.day, today.month, today.year);
                    break;
                }
                list->current->task.deadline = new_deadline;
                if (strcmp(list->current->task.status, "OVERDUE")==0){
                    snprintf(list->current->task.status, sizeof(list->current->task.status), "PENDING");
                }
                printf("Deadline update to %02d/%02d/%04d (Status: %s).\n",d,m,y, list->current->task.status);
                break;
            }
                
            case 14 :{
                if(list == NULL || list->head == NULL || list->size == 0){
                    printf("No tasks in the list.\n");
                    break;
                }

                char confirm[16];
                printf("Delete ALL overdue tasks pemanently (cannot be undone)? (y/n): ");
                if(scanf("%15s", confirm) != 1){
                    printf("Invalid input.\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    break;
                }
                if(confirm[0] != 'y' && confirm[0] != 'Y'){
                    printf("Cancelled.\n");
                    break;
                }

                int deleted_count = deleteOverdueTasks(list);
                printf("Deleted %d overdue task(s).\n", deleted_count);
                break;
            }
            case 15 :{
                if(list == NULL || list->head == NULL || list->size == 0){
                    printf("No tasks in list");
                    break;
                }

                int sub = 0;
                printf("Statistics:\n");
                printf("1. Highest priority task(s)\n");
                printf("2. Total estimated time\n");
                printf("3. Overdue task count\n");
                printf("Choice: ");
                if(scanf("%d", &sub) != 1){
                    printf("Invalid choice. \n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    break;
                }
                if (sub == 1){
                    displayHighestPriorityTask(list);
                }
                else if(sub == 2){
                    int total_time = getTotalEstimatedTime(list);
                    printf("Total estimated time: %d minutes.\n", total_time);
                }
                else if (sub == 3){
                    int overdue = countOverdueTasks(list);
                    printf("Overdue tasks: %d.\n", overdue);
                }
                else{
                    printf("Invalid statistics option.\n");
                }
                break;
            }
            case 16 :{
                if(list == NULL){
                    printf("Task list is not initialized.\n");
                    break;
                }
                char filename[256];
                printf("Enter filename to load: ");
                if (scanf(" %255[^\n]", filename) != 1){
                    printf("Invalid filename.\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    break;
                }
                FILE* fp = fopen(filename, "r");
                if(fp == NULL){
                    printf("Error: Could not open file \"%s\".\n", filename);
                    break;
                }
                fclose(fp);

                freeTaskList(list);
                list = createTaskList();
                if (list == NULL){
                    printf("Error: Memory allocation failed\n");
                    break;
                }

                loadTasksFromFile(list, filename);
                list->current = list->head;

                clearUndoHistory(&undo);

                printf("Loaded tasks from \"%s\" (%d task(s)). \n",filename, list->size);
                break;
            }
            case 17 :{
                if(list == NULL){
                    printf("Task list is not initialized.\n");
                    break;
                }
                char filename[256];
                printf("Enter filename to save: ");
                if(scanf(" %255[^\n]", filename) != 1){
                    printf("Invalid filename.\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    break;
                }
                saveToFile(list,filename);
                break;
            }
        
            default:
                break;
        }

    
    }

    freeTaskList(list);
    return 0;
}