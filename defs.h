//ΑΝΑΣΤΑΣΙΟΣ ΚΟΝΤΟΣ
//ΝΙΚΟΛΑΟΣ ΠΑΠΑΔΟΠΟΥΛΟΣ

#ifndef DEFS_H
#define DEFS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stddef.h>

//Declaration of struct statements
typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    int id;
    char title[50];
    int priority;
    int duration;
    Date deadline;
    char status[15];
} Task;

typedef struct Node {
    Task task;
    struct Node* next;
    struct Node* prev;

} Node;

typedef struct {
    Node* head;
    Node* tail;
    Node* current;
    int size;
} TaskList;

typedef struct {
    Task task;
    char actionType[15];
    int position;
} UndoAction;

typedef struct {
    UndoAction actions[10];
    int top;
} UndoStack;
TaskList* createTaskList(){
    TaskList* list = malloc(sizeof(TaskList));
    if (list == NULL)
        return NULL;
    list->head = NULL;
    list->tail = NULL;
    list->current = NULL;
    list->size = 0;
    return list;
}
//Declaration of Function Prototypes
//1.1
Date getCurrentDate() {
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
int isDateAfter(Date d1, Date d2) {
    if (d1.year != d2.year) return d1.year > d2.year;
    if (d1.month != d2.month) return d1.month > d2.month;
    return d1.day > d2.day;
}
void format_date(char *out, size_t out_size, int day, int month, int year){
    day = today.day;
    month = today.month;
    year = today.year;
    if(out == NULL || out_size == 0){
        return;
    }
    snprintf(out,out_size, "%02d/%02d/%04d", day,month,year);
}

//2.1
TaskList* createTaskList();
void addTask(TaskList* list, Task task);
void addTaskAt(TaskList* list, Task task, int position);
void deleteTask(TaskList* list, int position, UndoStack* us);
void completeTask(TaskList* list, UndoStack* us);
void nextTask(TaskList* list);
void previousTask(TaskList* list);
void goToTask(TaskList* list, int position);
void displayTasks(TaskList* list);
Node* searchByTitle(TaskList* list, char* title);
void searchByPriority(TaskList* list, int priority);

//2.2
void pushUndo(UndoStack* us, Task task, char* actionType, int position);
void undoLastAction(TaskList* list, UndoStack* us);
void displayUndoHistory(UndoStack* us);
void clearUndoHistory(UndoStack* us);

//2.4
void displayHighestPriorityTask(TaskList* list);
int getTotalEstimatedTime(TaskList* list);
int countOverdueTasks(TaskList* list);

//2.5
void loadTasksFromFile(TaskList* list, char* filename);
void saveToFile(TaskList* list, char* filename);

//Auxiliary Function Prototypes
void freeTaskList(TaskList* list);

#endif