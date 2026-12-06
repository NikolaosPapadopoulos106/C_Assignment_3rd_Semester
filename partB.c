//ΑΝΑΣΤΑΣΙΟΣ ΚΟΝΤΟΣ 3212024099
//ΝΙΚΟΛΑΟΣ ΠΑΠΑΔΟΠΟΥΛΟΣ 3212024171

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "defs.h"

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
int displayOverdueTasks(){

}
int checkOverdueTasks(List *head, List *deadline){
    int today_date = time_converter();
    for (List *curr = head; curr !=NULL; curr = curr->next){
        int y, m, d;
        if (curr->deadline !=NULL && sscanf (curr->deadline, "%d-%d-%d", &y, &m, &d) == 3 ){
            int task_date = y*10000 + m * 100 +d;
            if(task_date<today_date){
                return curr = 1;
                //MARK AS OVERDUE AND SAVE TO OVERDUE FILE
            }        
            else{
                //MARK AS NOT OVERDUE AND SAVE TO FILE
            }
        }
        else{
            printf("invalid task or date for task\n");
        }
    }
}
List *deleteOverdueTasks(List *head, List *deadline){
    int today_date = time_converter();
    int y,m,d;
    for (List *curr = head; curr!=NULL; curr= curr->next){
        if (curr->deadline !=NULL && sscanf(curr->deadline, "%d-%d-%d", &y,&m,&d)==3){
            int task_date = y*10000 + m*100 +d;
            if (task_date<today_date){

            }    
        }
    }

}
void renewDeadline(List *head, List deadline){
    List *curr = head;
    while (curr!=NULL){
    char answ;
    char new_date [15];
    if (checkOverdueDate(curr) == 1){
        printf("Task is overdue. Want to renew deadline? Y for yes N for no\n");
        scanf(" %c", &answ);
        if (answ == 'Y' || answ == 'y'){
            printf("Write new deadline request in the form YYYY-MM-DD: ");
            scanf("%14s", new_date);
            curr -> deadline;
        }
        else
        {
            List *next_node = curr->next;
            head = next_node;
            free(curr);
            curr = next_node;
        };
    }

    curr = curr->next;
}

}
int daysBetween(){

}
int isDateValid(List *head, List *deadline){
    List *curr = head;
    char currentdate[15] = deadline;
    int valid_date = time_converter();
    while (curr !=NULL){
        
        curr->next;
    }
}
int main(void){
}