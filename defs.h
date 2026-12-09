//ΑΝΑΣΤΑΣΙΟΣ ΚΟΝΤΟΣ
//ΝΙΚΟΛΑΟΣ ΠΑΠΑΔΟΠΟΥΛΟΣ

#ifndef DEFS_H
#define DEFS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
//Declaration of time_converter from seconds from 1/1/1970 to today's date 
int time_converter(void){
time_t now = time(NULL);
struct tm *today = localtime(&now);
char todays_date [15];

int cur_year = today->tm_year+1900;
int cur_month = today->tm_mon + 1;
int cur_day = today->tm_mday;
(char)cur_year, (char)cur_month, (char)cur_year;
todays_date[0]= cur_day;
todays_date[1]= cur_month;
todays_date[2]= cur_year;
return todays_date;
}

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
Date getCurrentDate();
int isDateAfter(Date d1, Date d2);
int daysBetween(Date d1, Date d2);

//2.1
TaskList* createTaskList();
void addTask(TaskList* list, Task task);
void addTaskAt(TaskList* list, Task task, int position);
void deleteTask(TaskList* list, int position, UndoStack* us);
void completeTask(TaskList* list, UndoStack* us);
int checkOverdueTasks(TaskList* list);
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

//2.3
void displayOverdueTasks(TaskList* list);
void renewDeadline(TaskList* list);
int deleteOverdueTasks(TaskList* list);

//2.4
void displayHighestPriorityTask(TaskList* list);
int getTotalEstimatedTime(TaskList* list);
int countOverdueTasks(TaskList* list);

//2.5
void loadTasksFromFile(TaskList* list, char* filename);
void saveToFile(TaskList* list, char* filename);

//Auxiliary Function Prototypes
void freeTaskList(TaskList* list);
int isDateValid(Date d);

#endif