//ΑΝΑΣΤΑΣΙΟΣ ΚΟΝΤΟΣ 3212024099
//ΝΙΚΟΛΑΟΣ ΠΑΠΑΔΟΠΟΥΛΟΣ 3212024171

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "defs.h"
Date today;  
int displayOverdueTasks(TaskList *list){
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
            format_date(deadline_str, sizeof(deadline_str),curr->task.deadline.day, curr->task.deadline.month, curr->task.deadline.year);
            printf("[ID: %d] %s (Deadline: %s)\n",curr->task.id, curr->task.title, deadline_str);
        }
    }
}

int checkOverdueTasks(TaskList *list){
    if(list==NULL || list->head == NULL){
        return;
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
}
TaskList *deleteOverdueTasks(TaskList *list, UndoStack* us){
    if(list==NULL || list->head == NULL){
        return;
    }    
    Date today = getCurrentDate();
    int today_num = today.year*10000 + today.month*100 + today.day;
    Node* curr = list->head;
    while (curr!=NULL){
        Node* next_node = curr->next;
    int task_num = curr->task.deadline.year*10000
                     + curr->task.deadline.month *100
                     + curr->task.deadline.day;
    if(strcmp(curr->task.status, "Completed")==0){
        curr=next_node;
        continue;
    }
    if(task_num < today_num){
        if (us != NULL){
            pushUndo(us, curr->task, "DELETE", 0);
        }
        if(list->current == curr){
            list->current = (next_node != NULL) ? next_node : curr -> prev;
        }
        if (curr->prev != NULL){
            curr->prev->next = next_node;
        }else{
            list->tail = curr->prev;
        }
        if(next_node !=NULL){
            next_node->prev = curr->prev;
        }else{
            list->tail = curr->prev;
        }
        free(curr);
        list->size--;
    }
    curr = next_node;
    }
}
void renewDeadline(TaskList *head, TaskList deadline){
    TaskList *curr = head;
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
            TaskList *next_node = curr->next;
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
int isDateValid(TaskList *head, TaskList *deadline){
    TaskList *curr = head;
    char currentdate[15] = deadline;
    while (curr !=NULL){
        if (())
        curr->next;
    }
}
int main(void){
}