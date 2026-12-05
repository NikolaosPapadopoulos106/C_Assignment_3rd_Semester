#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int time_converter(void){
time_t now = time(NULL);
struct tm *today = localtime(&now);

int cur_year = today->tm_year+1900;
int cur_month = today->tm_mon + 1;
int cur_day = today->tm_mday;
}

typedef struct List{
    char *task;
    char *deadline;
    struct List *next;
} List;

static List *make_node(char *task, char *deadline){
    List *n = malloc(sizeof(List));
    if (n == NULL){
        return NULL;
    }
    n->task = task;
    n->deadline = deadline;
    n->next = NULL;
    return n;
}   
List *addTaskAt(List *head, char *task, int index){
    (void)index;
    List *n = make_node(task, "2026-12-25");
    if (n == NULL){
        return head;
    }
    n->next = head;
    return n;

}
List *createTaskList(void){
    List *head = NULL;
    head = make_node("first thing", 0);
    head = make_node("second thing", 1);
    head = make_node ("third thing", 2);
    return head;
}
int deleteOverdueTask(){

}
int renewDeadline(){

}
int displayOverdueTasks(){

}
int checkOverdueDate(){

}
int daysBetween(){

}
int isValidDate(){

}
int main(void){
}