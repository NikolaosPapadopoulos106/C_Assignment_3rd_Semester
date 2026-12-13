//ΑΝΑΣΤΑΣΙΟΣ ΚΟΝΤΟΣ 3212024099
//ΝΙΚΟΛΑΟΣ ΠΑΠΑΔΟΠΟΥΛΟΣ 3212024171

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "defs.h"

typedef struct List{
    char *name;
    char *task;
    char *deadline;
    struct List *next;
} List;
Date today;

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
int displayOverdueTasks(List *head){
    char today_str[16];
    format_date(today_str, sizeof(today_str),today.day,today.month,today.year);
    for (List *curr = head; curr !=NULL; curr = curr->next){
        int y, m, d;
        if (curr->deadline !=NULL && sscanf (curr->deadline, "%d-%d-%d", &y, &m, &d) == 3 ){
            int task_date = y*10000 + m * 100 +d;
            if(task_date<today_str){
                
            }
    }

}
int checkOverdueTasks(List *head, List *deadline){
    char today_str[16];
    format_date(today_str, sizeof(today_str),today.day,today.month,today.year);
    for (List *curr = head; curr !=NULL; curr = curr->next){
        int y, m, d;
        if (curr->deadline !=NULL && sscanf (curr->deadline, "%d-%d-%d", &y, &m, &d) == 3 ){
            int task_date = y*10000 + m * 100 +d;
            if(task_date<today_str){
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
    while (curr !=NULL){
        if (())
        curr->next;
    }
}
int main(void){
}