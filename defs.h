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

//Declaration of Function Prototypes
//1.1
Date getCurrentDate(void);
static inline int isDateAfter(Date d1, Date d2) {
    if (d1.year != d2.year) return d1.year > d2.year;
    if (d1.month != d2.month) return d1.month > d2.month;
    return d1.day > d2.day;
}
static inline void format_date(Date today, char* buf, size_t size){
    snprintf(buf,size, "%02d/%02d/%04d", today.day, today.month, today.year);
}

//2.1
static inline TaskList* createTaskList(void){
    TaskList* list = (TaskList*)malloc(sizeof(TaskList));
    if (list == NULL) {
        return NULL;
    }
    list->head = NULL;
    list->tail = NULL;
    list->current = NULL;
    list->size = 0;
    return list;
}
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
int isDateValid(int d, int m, int y);
int loadTasksFromFile(TaskList* list, const char* filename);
int deleteOverdueTasks(TaskList* list, UndoStack* us);
void displayOverdueTasks(TaskList* list);
int saveToFile(const TaskList* list, const char* filename);
//Auxiliary Function Prototypes
void freeTaskList(TaskList* list);

#endif