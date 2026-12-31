//ΑΝΑΣΤΑΣΙΟΣ ΚΟΝΤΟΣ 3212024099
//ΝΙΚΟΛΑΟΣ ΠΑΠΑΔΟΠΟΥΛΟΣ 3212024171

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "defs.h"
Date today;  
void displayOverdueTasks(TaskList *list){
    if(list==NULL || list->head == NULL){
        return;
    }    
    Date today = getCurrentDate();
    int today_num = today.year*10000 + today.month*100 + today.day;
    for (Node* curr = list->head; curr!=NULL; curr=curr->next){
        int task_num = curr->task.deadline.year*10000
                     + curr->task.deadline.month *100
                     + curr->task.deadline.day;

        if(task_num < today_num){
            char deadline_str[16];
            snprintf(deadline_str, sizeof(deadline_str), "%02d/%02d/%04d",
         curr->task.deadline.day, curr->task.deadline.month, curr->task.deadline.year);
            printf("[ID: %d] %s (Deadline: %s)\n",curr->task.id, curr->task.title, deadline_str);
        }
    }
}

int checkOverdueTasks(TaskList *list){
    if(list==NULL || list->head == NULL){
        return 0;
    }    
    Date today = getCurrentDate();
    int today_num = today.year*10000 + today.month*100 + today.day;
    int overdue_count=0;
    for (Node* curr = list->head; curr!=NULL; curr=curr->next){
        Node* next_node = curr->next;
        int task_num = curr->task.deadline.year*10000
                     + curr->task.deadline.month *100
                     + curr->task.deadline.day;
        if(strcmp(curr->task.status, "Completed")==0){
        curr=next_node;
        continue;
    }
        if(task_num<today_num){
            snprintf(curr->task.status, sizeof(curr->task.status), "Overdue");
            overdue_count++;
        }
    }
    return overdue_count;
}
static int is_node_overdue(const Node* node, int today_num){
    if(node==NULL || strcmp(node->task.status, "Completed")==0){
        return 0;
    }
    int task_num = node->task.deadline.year*10000
                     + node->task.deadline.month *100
                     + node->task.deadline.day;
    return task_num <today_num;
}
int deleteOverdueTasks(TaskList *list, UndoStack* us){
    if(list==NULL || list->head == NULL){
        return 0;
    }    
    int removed = 0;
    Date today = getCurrentDate();
    int today_num = today.year*10000 + today.month*100 + today.day;
    Node* curr = list->head;
    int index = 0;
    while (curr!=NULL){
        Node* next_node = curr->next;
        if(is_node_overdue(curr, today_num)){
            deleteTask(list,index,us);
            removed++;
        }
        else{
            index++;
        }
        curr = next_node;
    }
    return removed;
}

void renewDeadline(TaskList *list, UndoStack* us){
    if(list == NULL || list->head ==NULL){
        return;
    }
    Date today = getCurrentDate();
    int today_num = today.year *10000 + today.month *100 +today.day;
    Node* curr = list->head;
    int index = 0;
    while (curr != NULL){
        if (is_node_overdue(curr,today_num)){
            char answ;
            char new_date[16];
            printf("Task \"%s\" is overdue. Renew deadline? (Y/N): ",curr->task.title);
            if (scanf(" %c", &answ)==1 && (answ=='Y' || answ=='y')){
                printf("Enter new deadline (DD/MM/YYYY): ");
                int d, m, y;
                if (scanf("%15s", new_date)==1 && sscanf(new_date, "%d/%d/%d", &d,&m,&y)==3 && isDateValid(d,m,y)){
                    curr->task.deadline.day = d;
                    curr->task.deadline.month = m;
                    curr->task.deadline.year = y;
                    snprintf(curr->task.status, sizeof(curr->task.status), "Pending");
                }
                else{
                    printf("Invalid date. Keeping task as-is.\n");
                }
            }
            else{
                deleteTask(list,index,us);
            }
        }
        else {
            index++;
        }
    }

}

int daysBetween(){
    return 0;
}
void clearUndoHistory(UndoStack* us){
    if (us == NULL)return;
    us->top = -1;
}
void displayUndoHistory(UndoStack* us){
    if(us == NULL || us->top <0){
        printf("Undo history is empty.\n");
        return;
    }
    for (int i = us->top; i >= 0; i--) {
        UndoAction act = us->actions[i];
        printf("%d. [%s] %s (pos %d)\n",
               us->top - i + 1, act.actionType, act.task.title, act.position + 1);
    }
}
void undoLastAction(TaskList* list, UndoStack* us) {
    if (list == NULL || us == NULL || us->top < 0) {
        printf("Nothing to undo.\n");
        return;
    }
    UndoAction act = us->actions[us->top--];
    if (strcmp(act.actionType, "COMPLETED") == 0) {
        snprintf(act.task.status, sizeof(act.task.status), "Pending");
    }
    if (act.position < 0 || act.position > list->size) {
        addTask(list, act.task);
    } else {
        addTaskAt(list, act.task, act.position);
    }
}
static int is_leap_year(int year){
    return (year%4 == 0 && year%100 != 0) || (year%400 == 0);
}
int isDateValid(int day, int month, int year){
    if(year<2000 || month<1 || month>12 || day<1){
        return 0 ;
    }
    static const int days_in_month[13] = {
        0,31,28,31,30,31,30,31,31,30,31,30,31
    };
    int max_day = days_in_month[month];
    if (month == 2 && is_leap_year(year)){
        max_day = 29;
    }
    return day <=max_day;
}
int saveToFile(const TaskList* list, const char* filename){
    if(list == NULL || filename == NULL){
        return 0;
    }
    FILE* fp = fopen(filename, "w");
    if (fp == NULL){
        perror("Failled to open file for writing");
        return 0;
    }
    for (const Node* curr = list->head; curr!=NULL; curr = curr->next){
        char deadline_str[16];
        snprintf(deadline_str, sizeof(deadline_str), "%02d/%02d/%04d",
         curr->task.deadline.day, curr->task.deadline.month, curr->task.deadline.year);
        fprintf(fp, "%d/%s/%d/%d/%s/%s\n", curr->task.id, curr->task.title, curr->task.priority, curr->task.duration, deadline_str, curr->task.status);
    }
    fclose(fp);
    return 1;
}
int loadTasksFromFile(TaskList* list, const char* filename){
    if (list==NULL || filename == NULL){
        return 0;
    }
    FILE* fp = fopen(filename, "r");
    if (fp == NULL){
        perror("failed to open file for reading");
        return 0;
    }
    char line [256];
    int loaded = 0;
    while (fgets(line,sizeof(line), fp)!= NULL){
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0'){
            continue;
        }
        Task t = {0};
        int parsed = sscanf(line, "%d/%49[^/]/%d/%d/%d/%d/%d/%14[^\n]",
                            &t.id, t.title, &t.priority, &t.duration,
                            &t.deadline.day, &t.deadline.month, &t.deadline.year, t.status);

        if (parsed != 8) {
            fprintf(stderr, "Skipping malformed line: %s\n", line);
            continue;
        }
        if (!isDateValid(t.deadline.day, t.deadline.month, t.deadline.year)) {
            fprintf(stderr, "Skipping task %d due to invalid date: %02d/%02d/%04d\n",
                    t.id, t.deadline.day, t.deadline.month, t.deadline.year);
            continue;
        }

        addTask(list, t);
        loaded++;
    }
    fclose(fp);
    return loaded;
}