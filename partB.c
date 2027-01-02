//ΑΝΑΣΤΑΣΙΟΣ ΚΟΝΤΟΣ 3212024099
//ΝΙΚΟΛΑΟΣ ΠΑΠΑΔΟΠΟΥΛΟΣ 3212024171

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "defs.h"

int isDateAfter(Date d1, Date d2){
    if (d1.year != d2.year)
        return d1.year > d2.year;
    
    if (d1.month != d2.month)
        return d1.month >d2.month;
    
    return d1.day > d2.day;
}

void displayOverdueTasks(TaskList *list){
    if(list==NULL || list->head == NULL){
        printf("No tasks found\n");
        return;
    }  

    Date today = getCurrentDate();
    int pos = 1;
    int temp = 0;

    for (Node* curr = list->head; curr != NULL; curr = curr->next, pos++){
        if (strcmp(curr->task.status, "OVERDUE") == 0){
            int late = daysBetween(curr->task.deadline, today);
                printf("%d. [ID: %d] %s | (Deadline: %02d/%02d/%04d) | %d days late\n",pos, curr->task.id, curr->task.title, curr->task.deadline.day, curr->task.deadline.month, curr->task.deadline.year, late);
                temp = 1;
        }    
    }
    if (!temp)
        printf("No overdue tasks found\n");
}

int checkOverdueTasks(TaskList *list){
    if(list==NULL || list->head == NULL){
        return 0;
    }

    Date today = getCurrentDate();
    int overdue_count=0;

    for (Node* curr = list->head; curr!=NULL; curr=curr->next){
        if(strcmp(curr->task.status, "PENDING") == 0 && isDateAfter(today, curr->task.deadline)){
            snprintf(curr->task.status, sizeof(curr->task.status), "OVERDUE");
            printf("Task : %s is overdue\n", curr->task.title);
            overdue_count++;
        }
    }
    return overdue_count;
}

int deleteOverdueTasks(TaskList *list){
    if(list==NULL || list->head == NULL){
        return 0;
    }    
    int removed = 0;
    Node* curr = list->head;

    while (curr!=NULL){
        Node* next_node = curr->next;
        if(strcmp(curr->task.status, "OVERDUE") == 0){
            if (list->current == curr){
                list->current = (curr->next != NULL) ? curr->next : curr->prev;
            }
            if (curr->prev != NULL){
                curr->prev->next = curr->next;
            }else {
                list->head = curr->next;
            }
            if (curr->next != NULL){
                curr->next->prev = curr->prev;
            }else {
                list->tail = curr->prev;
            }
            free(curr);
            list->size--;
            removed++;
        }
        curr = next_node;
    }
    return removed;
}

void renewDeadline(TaskList *list){
    if(list == NULL || list->current ==NULL){
        printf("No renewable tasks\n");
        return;
    }
    
    printf("current tasks: -%s- | (Deadline: %02d/%02d/%04d) | Status: %s\n", list->current->task.title, list->current->task.deadline.day, list->current->task.deadline.month, list->current->task.deadline.year, list->current->task.status);    

    char date_str[16];
    int d = 0, m = 0, y = 0;
    char extra;
    printf("Please type in a new deadline (DD/MM/YYYY): ");
    if (scanf("%15s", date_str) != 1 || sscanf(date_str, "%d/%d/%d%c", &d, &m, &y, &extra) != 3 || !isDateValid(d, m, y)){
        printf("Invalid date format or calendar date\n");
        int temp;
        while ((temp = getchar()) != '\n' && temp != EOF){}
        return;
    }

    Date new_deadline = {d, m, y};
    Date today = getCurrentDate();
    if (isDateAfter(today, new_deadline)){
        printf("New deadline cannot be earlier than today %02d/%02d/%04d\n", today.day, today.month, today.year);
        return;
    }

    list->current->task.deadline = new_deadline;
    if (strcmp(list->current->task.status, "OVERDUE") == 0)
        snprintf(list->current->task.status, sizeof(list->current->task.status), "PENDING");
    
    printf("Deadline has been updated to %02d/%02d/%04d | Status: %s\n", d, m, y, list->current->task.status);
}

static int is_leap_year(int year){
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static long dateToDays(Date d) {
    static const int days_in_Month[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    long days = d.day;
    for (int m = 1; m <d.month; m++){
        days += days_in_Month[m];
        if (m == 2 && is_leap_year(d.year))
            days += 1;
    }  
    int y = d.year - 1;
    days += (long)y * 365 + y / 4 - y /  100 + y / 400;
    return days;
}

int daysBetween(Date d1, Date d2){
    long diff = dateToDays(d2) - dateToDays(d1);
    if (diff < 0){
        diff = -diff;
    }
    return (int)diff;
}

void pushUndo(UndoStack* us, Task task, char* actionType, int position){
    if (us == NULL || actionType == NULL)
        return;

    if (us->top >= 9){
        UndoStack temp;
        temp.top = -1;
        while (us->top >= 0){
            temp.actions[++temp.top] = us->actions[us->top--];
        }
        temp.top--;
        while (temp.top >= 0){
            us->actions[++us->top] = temp.actions[temp.top--];
        }
    }
    us->top++;
    us->actions[us->top].task = task;
    snprintf(us->actions[us->top].actionType, sizeof(us->actions[us->top].actionType), "%s", actionType);
    us->actions[us->top].position = position;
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
    UndoStack temp;
    temp.top = -1;
    int idx = 1;
    while (us->top >= 0) {
        UndoAction act = us->actions[us->top--];
        printf("%d. [%s] %s (pos %d)\n", idx++, act.actionType, act.task.title, act.position + 1);
        temp.actions[++temp.top] = act;
    }
    while (temp.top >= 0){
        us->actions[++us->top] = temp.actions[temp.top--];
    }
}

void undoLastAction(TaskList* list, UndoStack* us) {
    if (list == NULL || us == NULL || us->top < 0) {
        printf("Nothing to undo.\n");
        return;
    }
    UndoAction act = us->actions[us->top--];
    if (strcmp(act.actionType, "COMPLETE") == 0) {
        Date today = getCurrentDate();
        if (isDateAfter(today, act.task.deadline)){
            snprintf(act.task.status, sizeof(act.task.status), "OVERDUE");
            printf("Note: \"%s\" deadline has passed, restored as OVERDUE\n", act.task.title);
        }else {
            snprintf(act.task.status, sizeof(act.task.status), "PENDING");
            printf("Task: \"%s\" restored as PENDING\n", act.task.title);
        }
    } else {
        printf("Task \"%s\" restored\n", act.task.title);
    }
    if (act.position < 0 || act.position > list->size){
        addTask(list, act.task);
    }else {
        addTaskAt(list, act.task, act.position);
    }
}
 


int isDateValid(int day, int month, int year){
    if(year < 1 || month < 1 || month > 12 || day < 1){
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
        perror("Failed to open file for writing");
        return 0;
    }
    for (const Node* curr = list->head; curr!=NULL; curr = curr->next){
        char deadline_str[16];
        snprintf(deadline_str, sizeof(deadline_str), "%02d/%02d/%04d",
         curr->task.deadline.day, curr->task.deadline.month, curr->task.deadline.year);
        fprintf(fp, "%d;%s;%d;%d;%s;%s\n", curr->task.id, curr->task.title, curr->task.priority, curr->task.duration, deadline_str, curr->task.status);
    }
    fclose(fp);
    printf("Tasks saved to: -%s-\n", filename);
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
        int parsed = sscanf(line, "%d;%49[^;]; %d; %d; %d/%d/%d; %14s",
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

        if (t.priority < 1 || t.priority > 3) {
            fprintf(stderr, "Skipping task %d due to invalid priority: %d\n", t.id, t.priority);
                continue;
        }
        if (t.duration < 0) {
            fprintf(stderr, "Skipping task %d due to invalid duration: %d\n", t.id, t.duration);
                continue;
        }
        if (strcmp(t.status, "PENDING") != 0 &&
            strcmp(t.status, "OVERDUE") != 0 &&
            strcmp(t.status, "COMPLETED") != 0) {
            fprintf(stderr, "Skipping task %d due to invalid status: %s\n", t.id, t.status);
                continue;
        }
        addTask(list, t);
        loaded++;
    }
    fclose(fp);
    return loaded;
}