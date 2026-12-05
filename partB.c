#include <stdio.h>
#include <stdlib.h>
#include <time.h>
typedef struct List{
    char *word;
    struct List *next;
} List;

List *make_node(char *word){
    List *n = malloc(sizeof(List));
    if (n == NULL){
        return NULL;
    }
    n->word = word;
    n->next = NULL;
    return n;
}   
int createTaskList(){

}
int addTaskAt(){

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