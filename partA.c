//ΑΝΑΣΤΑΣΙΟΣ ΚΟΝΤΟΣ 3212024099
//ΝΙΚΟΛΑΟΣ ΠΑΠΑΔΟΠΟΥΛΟΣ 3212024171

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "defs.h"

TaskList* createTaskList(void){
    TaskList* list = malloc(sizeof(TaskList));
    if (list == NULL)
        return NULL;
    list->head = NULL;
    list->tail = NULL;
    list->current = NULL;
    list->size = 0;
    return list;
}

Date getCurrentDate(void){
 // time(NULL): επιστρέφει την τρέχουσα χρονική στιγμή ως αριθμό
 // δευτερολέπτων από την 1/1/1970 (τύπος time_t)
 time_t t = time(NULL);
 // localtime(): μετατρέπει αυτόν τον αριθμό σε ημερομηνία και ώρα
 // της τοπικής ζώνης ώρας, μέσα σε μια δομή struct tm
 // (με πεδία για ημέρα, μήνα, έτος, ώρα, λεπτά κ.λπ.)
 struct tm* tm_info = localtime(&t);
 Date today;
 // tm_mday: η ημέρα του μήνα (1-31), την παίρνουμε όπως είναι
 today.day = tm_info->tm_mday;
 // tm_mon: ο μήνας μετράει από το 0 (0 = Ιανουάριος, 11 = Δεκέμβριος),
 // γι' αυτό προσθέτουμε 1 για να πάρουμε τον κανονικό αριθμό μήνα (1-12)
 today.month = tm_info->tm_mon + 1;
 // tm_year: τα έτη μετράνε από το 1900 (π.χ. 126 = 2026),
 // γι' αυτό προσθέτουμε 1900 για να πάρουμε το πραγματικό έτος
 today.year = tm_info->tm_year + 1900;
 return today;
}

void displayTasks(TaskList* list){
    if (list == NULL || list->head == NULL) {
        printf("No tasks in the list.\n");
        return;
    }
    Date today = getCurrentDate();
    int idx = 1;
    for (Node* curr = list->head; curr != NULL; curr = curr->next, idx++) {
        char marker = (curr == list->current) ? '*' : ' ';
        const Task* t = &curr->task;
        if (strcmp(t->status, "OVERDUE") == 0) {
            int late = daysBetween(t->deadline, today);
            printf("%c %d. [ID %d] %s | Priority: %d | %d min | %02d/%02d/%04d | %s [ΕΚΠΡΟΘΕΣΜΗ] (%d days late)\n",
                   marker, idx, t->id, t->title, t->priority, t->duration,
                   t->deadline.day, t->deadline.month, t->deadline.year, t->status, late);
        } else {
            int diff = daysBetween(today, t->deadline);
            if (isDateAfter(today, t->deadline)){
                printf("%c %d. [ID %d] %s | Priority: %d | %d min | %02d/%02d/%04d | %s (passed %d days ago)\n",
                       marker, idx, t->id, t->title, t->priority, t->duration,
                       t->deadline.day, t->deadline.month, t->deadline.year, t->status, diff);
            } else if (diff == 0){
                printf("%c %d. [ID %d] %s | Priority: %d | %d min | %02d/%02d/%04d | %s (due today)\n",
                       marker, idx, t->id, t->title, t->priority, t->duration,
                       t->deadline.day, t->deadline.month, t->deadline.year, t->status);
            } else {
                printf("%c %d. [ID %d] %s | Priority: %d | %d min | %02d/%02d/%04d | %s (%d days left)\n",
                       marker, idx, t->id, t->title, t->priority, t->duration,
                       t->deadline.day, t->deadline.month, t->deadline.year, t->status, diff);
            }
        }
    }
    printf("Total tasks: %d | Total estimated time: %d min\n",
           list->size, getTotalEstimatedTime(list));
}

void freeTaskList(TaskList* list){
    if (list == NULL)
        return;
    Node* curr = list->head;
    while (curr != NULL){
        Node* nextNode = curr->next;
        free(curr);
        curr = nextNode;
    }
    free(list);
}

Node* searchByTitle(TaskList* list, char* title){
    if (list == NULL || title == NULL){
        return NULL;
    }
    Node* curr = list->head;
    while (curr != NULL){
        if (strcmp(curr->task.title, title) == 0){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

void addTask(TaskList* list, Task task){
    if (list == NULL){
        return;
    }
    Node* newNode = malloc(sizeof(Node));
    if (newNode == NULL){
        return;
    }
    newNode->task = task;
    newNode->next = NULL;
    newNode->prev = NULL;

    if (list->head == NULL){
        list->head = newNode;
        list->tail = newNode;
        list->current = newNode;
    }else {
        newNode->prev = list->tail;
        list->tail->next = newNode;
        list->tail = newNode;
    }
    list->size++;
}

void addTaskAt(TaskList* list, Task task, int position){
    if (list == NULL || position < 0 || position > list->size){
        printf("Invalid position\n");
        return;
    }
    
    if (position == list->size){
        addTask(list, task);
        return;
    }
    Node* newNode = malloc(sizeof(Node));
    if (newNode == NULL){
        return;
    }
    newNode->task = task;
    if (position == 0){
        newNode->prev = NULL;
        newNode->next = list->head;
        list->head->prev = newNode;
        list->head = newNode;
    }else {
        Node* curr = list->head;
        for (int i = 0; i < position; i++){
            curr = curr->next;
        }
        newNode->next = curr;
        newNode->prev = curr->prev;
        curr->prev->next = newNode;
        curr->prev = newNode;
    }
    list->size++;
}

void nextTask(TaskList* list){
    if (list == NULL || list->current == NULL){
        printf("No current tasks at the moment\n");
        return;
    }

    if (list->current->next != NULL) {
        list->current = list->current->next;
        printf("Current task: %s\n", list->current->task.title);
    }else 
        printf("Already on the last task\n");
}

void previousTask(TaskList* list){
    if (list == NULL || list->current == NULL){
        printf("No current tasks at the moment\n");
        return;
    }

    if (list->current->prev != NULL){
        list->current = list->current->prev;
        printf("Current task: %s\n", list->current->task.title);
    }else {
        printf("Currently on the first task\n");
    }
}

void goToTask(TaskList* list, int position){
    if (list == NULL || position < 0 || position >= list->size){
        printf("Invalid position\n");
        return;
    }
    Node* curr;
    if (position <= list->size / 2){
        curr = list->head;
        for (int i = 0; i < position; i++){
            curr = curr->next;
        }
    }else {
        curr = list->tail;
        for (int i = list->size - 1; i > position; i--)
        curr = curr->prev;
    }
    
    list->current = curr;
    printf("Moving to task %d. | -%s-\n", position + 1, list->current->task.title);
}

void deleteTask(TaskList* list, int position, UndoStack* us){
    if (list == NULL || position < 0 || position >= list->size){
        printf("Error: Index out of range\n");
        return;
    }
    Node* curr = list->head;
    for(int i = 0; i < position; i++){
        curr = curr->next;
    }
    if (us != NULL)
        pushUndo(us, curr->task, "DELETE", position);

    if (list->current == curr){
        if (curr->next != NULL){
            list->current = curr->next;
        }else {
            list->current = curr->prev;
        }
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
    printf("Task deleted\n");
}

void completeTask(TaskList* list, UndoStack* us){
    if (list == NULL || list->current == NULL){
        printf("You are all caught up\n");
        return;
    }
    int position = 0;
    Node* tcomp = list->head;
    while (tcomp != NULL && tcomp != list->current){
        tcomp = tcomp->next;
        position++;
    }
    Node* target = list->current;
    Node* nextCurr = (target->next != NULL) ? target->next : target->prev;
    
    strcpy(target->task.status, "COMPLETED");
    if (us != NULL){
        pushUndo(us, target->task, "COMPLETE", position);
    }
    printf("-%s- is completed. Good job, keep it up!\n", list->current->task.title);

    if (target->prev != NULL){
        target->prev->next = target->next;
    }else {
        list->head = target->next;
    }

    if (target->next != NULL){
        target->next->prev = target->prev;
    }else {
        list->tail = target->prev;
    }

    free(target);
    list->size--;
    list->current = nextCurr;
}

void searchByPriority(TaskList* list, int priority){
    if (list == NULL || list->head == NULL){
        printf("No tasks found\n");
        return;
    }
    int vsrch = 0;
    Node* curr = list->head;
    while (curr != NULL){
        if (curr->task.priority == priority){
            printf("[ID: %d] | -%s- | Duration: %d min | Status: %s\n", curr->task.id, curr->task.title, curr->task.duration, curr->task.status);
            vsrch = 1;
        }
        curr = curr->next;
    }
    if (!vsrch) 
        printf("Couldn't find any tasks with that priority\n");
}

void displayHighestPriorityTask(TaskList* list){
    if (list == NULL || list->head == NULL){
        printf("No tasks found\n");
        return;
    } 
    
    int leastP = list->head->task.priority;
    for (Node* curr = list->head->next; curr != NULL; curr = curr->next){
        if (curr->task.priority < leastP)
            leastP = curr->task.priority;
    }

    for (Node* curr = list->head; curr != NULL; curr = curr->next){
        if (curr->task.priority == leastP){
            printf("[ID: %d] | -%s- | Duration: %d min | Status: %s\n", curr->task.id, curr->task.title, curr->task.duration, curr->task.status);
        }        
    }
}

int getTotalEstimatedTime(TaskList* list){
    if (list == NULL)
        return 0;

    int teto = 0;
    Node* curr = list->head;
    while (curr != NULL){
        teto += curr->task.duration;
        curr = curr->next;
    }
    return teto;
}

int countOverdueTasks(TaskList* list){
    if (list == NULL)
        return 0;

    int overT = 0;
    Node* curr = list->head;
    while (curr != NULL){
        if (strcmp(curr->task.status, "OVERDUE") == 0)
            overT++;
        
        curr = curr->next;
    }
    return overT;
}