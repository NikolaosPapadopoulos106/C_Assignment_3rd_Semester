//ΑΝΑΣΤΑΣΙΟΣ ΚΟΝΤΟΣ 3212024099
//ΝΙΚΟΛΑΟΣ ΠΑΠΑΔΟΠΟΥΛΟΣ 3212024171

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "defs.h"

int main(void){
    UndoStack undo;
    undo.top = -1;
    TaskList* list = createTaskList();
    Date today = getCurrentDate();
    int option = 1;
    while (option != 0){
        today = getCurrentDate();
        checkOverdueTasks(list);
        printf("\n");
        printf("\n");
        printf ("Διαχείριση εργασιών [Σήμερα: %02d/%02d/%04d]\n",  today.day, today.month, today.year);
        printf("1.Ολοκλήρωση τρέχουσας εργασίας\n");
        printf("2.Επόμενη εργασία\n");
        printf("3.Προηγούμενη εργασία\n");
        printf("4.Αναίρεση τελευταίας ενέργειας (Undo)\n");
        printf("5.Μετάβαση σε θέση\n");
        printf("6.Προβολή εργασιών\n");
        printf("7.Προσθήκη εργασίας\n");
        printf("8.Διαγραφή εργασίας\n");
        printf("9.Αναζήτηση εργασίας\n");
        printf("10.Προβολή ιστορικού αναίρεσης\n");
        printf("11.Εκκαθάριση ιστορικού αναίρεσης\n");
        printf("12.Προβολή εκπρόθεσμων εργασιών\n");
        printf("13.Ανανέωση προθεσμίας τρέχουσας εργασίας\n");
        printf("14.Διαγραφή όλων των εκπρόθεσμων εργασιών\n");
        printf("15.Στατιστικά\n");
        printf("16.Φόρτωση από αρχείο\n");
        printf("17.Αποθήκευση σε αρχείο\n");
        printf("0.Έξοδος\n");
        printf("Εισάγετε επιλογή: ");
        if (scanf("%d", &option) != 1){
            printf("Εσφαλμένη επιλογή, ξαναδοκιμάστε\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF){}
            option = -1;
            continue;
        }

        while (option <0 || option > 17){ 
            printf("Εσφαλμένη επιλογή, ξαναδοκιμάστε\n");
            printf("Εισάγετε επιλογή: ");
            if (scanf("%d", &option) !=1){
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF){}
                option = -1;
            }
        }
        
        switch (option)
        { 
            case 0 :
                printf("Τερματισμός προγράμματος\nΚαλή Συνέχεια!!!\n");
                freeTaskList(list);
                list = NULL;
                return 0;
        
            case 1 :{
                completeTask(list, &undo);
                break;
            }
                
            case 2 :{
                if(list == NULL || list->current == NULL){
                    printf("Δεν υπάρχουν εργασίες στην λίστα.\n");
                    break;
                }

                if(list->current->next == NULL){
                    printf("Ήδη στην τελευταία εργασία.\n");
                    break;
                }
                nextTask(list);
                break;
            }
                
            case 3 :{
                if(list == NULL || list->current == NULL){
                    printf("Δεν υπάρχουν εργασίες στην λίστα.\n");
                    break;
                }
                previousTask(list);
                break;
            }
            case 4 :{
                if(list == NULL){
                    printf("Η λίστα εργασιών δεν έχει αρχικοποιηθεί.\n");
                    break;
                }
                undoLastAction(list, &undo);
                break;
            }
            case 5 :{
                if(list == NULL || list->head == NULL || list->size <=0){
                    printf("Δεν υπάρχουν εργασίες στην λίστα.\n");
                    break;
                }
                int pos = 0;
                printf("Εισαγωγή θέσης (1-%d): ", list->size);
                if(scanf("%d", &pos) !=1 || pos < 1 || pos > list->size){
                    printf("Εσφαλμένη είσοδος.\n");
                    int ch;
                    while((ch = getchar()) != '\n' && ch != EOF){}
                    break;
                }
                goToTask(list,pos - 1);
                break;
            }
            case 6 :{
                if(list == NULL || list->head == NULL || list->size == 0){
                    printf("Δεν υπάρχουν εργασίες στην λίστα.\n");
                    break;
                }
                displayTasks(list);
                break;
            }
            case 7 :{
                if(list == NULL){
                    printf("Η λίστα εργασιών δεν έχει αρχικοποιηθεί.\n");
                    break;
                }
                Task t;
                memset(&t, 0, sizeof(t));

                printf("Title: ");
                if(scanf(" %49[^\n]", t.title)!= 1){
                    printf("Εσφαλμένος τίτλος. \n");
                    int ch;
                    while((ch = getchar()) != '\n' && ch != EOF) {}
                    break;
                }
                if (strchr(t.title, ';') != NULL){
                    printf("Σφάλμα: Ο τίτλος δεν μπορεί να περιέχει ';'.\n");
                    break;
                }

                int duplicate = 0;
                for (Node* curr = list->head; curr != NULL; curr = curr->next){
                    if (strcmp(curr->task.title, t.title) == 0){
                        duplicate = 1;
                        break;
                    }
                }
                if(duplicate){
                    printf("Σφάλμα: Μια εργασία με τίτλο \"%s\" ήδη υπάρχει.\n", t.title);
                    break;
                }

                printf("Προτεραιότητα (1=Υψηλή, 2=Μέτρια, 3=Χαμηλή): ");
                if(scanf("%d", &t.priority) != 1 || t.priority <1 || t.priority >3){
                    printf("Εσφαλμένη προτεραιότητα.\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF){}
                    break;
                }

                printf("Εκτιμώμενη διάρκεια (σε λεπτά): ");
                if(scanf("%d", &t.duration) != 1 || t.duration < 0){
                    printf("Εσφαλμένη διάρκεια.\n");
                    int ch;
                    while((ch = getchar()) != '\n' && ch != EOF){}
                    break;
                }

                char date_str[16];
                char extra;
                printf("Προθεσμία (DD/MM/YYYY): ");
                if (scanf("%15s", date_str) != 1 || sscanf(date_str, "%d/%d/%d%c", &t.deadline.day, &t.deadline.month, &t.deadline.year, &extra) != 3 ||!isDateValid(t.deadline.day, t.deadline.month, t.deadline.year)) {
                    printf("Εσφαλμένη ημερομηνία.\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF){}
                    break;
                }
              
                snprintf(t.status, sizeof(t.status), "ΑΝΑΜΕΝΕΤΑΙ");
                int max_id = 0;
                for (Node* curr = list->head; curr != NULL; curr = curr->next){
                    if(curr->task.id > max_id){
                        max_id = curr->task.id;
                    }
                }
                t.id = max_id +1;
                
                int mode = 0;
                printf("Θέση προσθήκης?\n1. Τέλος της λίστα\n2. Συγκεκριμένη θέση\nΕπιλογή: ");
                if(scanf("%d", &mode) != 1){
                    printf("Εσφαλμένη επιλογή.\n");
                    int ch;
                    while((ch = getchar()) != '\n' && ch != EOF){}
                    break;
                }

            if(mode == 1) {
                addTask(list, t);
                printf("Εργασία #%d '%s' προστέθηκε στο τέλος.\n", t.id, t.title);
            }else if (mode == 2){
                int pos = 0;
                printf("Εισαγωγή θέση(1-%d): ", list->size +1);
                if(scanf("%d", &pos) != 1 || pos < 1 || pos > list->size + 1){
                    printf("Εσφαλμένη θέση.\n");
                    int ch;
                    while((ch = getchar()) != '\n' && ch != EOF){}
                    break;
                }
                addTaskAt(list, t, pos - 1);
                printf("Εργασία #%d \"%s\" προστέθηκε στη θέση %d.\n", t.id, t.title, pos);
            }else {
                printf("Εσφαλμένη επιλογή υποεπιλογής.\n");
            }
            break;
}
            
            case 8 :{
                if(list == NULL || list->head == NULL || list->size <= 0){
                    printf("Η λίστα εργασίων είναι άδεια.\n");
                    break;
                }

                int pos = 0;
                printf("Εισαγωγή θέσης για διαγραφή(1-%d): ", list->size);
                if(scanf("%d", &pos) !=1){
                    printf("Εσφαλμένη είσοδος.\n");
                    int ch;
                    while((ch = getchar()) != '\n' && ch!= EOF){}
                    break;
                }
                if (pos<1 || pos>list->size){
                    printf("Εσφαλμένη θέση. Πρέπει να είναι μεταξύ 1 και %d.\n", list->size);
                    break;
                }
                deleteTask(list, pos - 1, &undo);
                break;
            }
            case 9 :{
                if(list == NULL || list->head == NULL){
                    printf("Η λίστα εργασίων είναι άδεια.\n");
                    break;
                }
                int mode = 0;
                printf("Εύρεση με: \n1. Τίτλο\n2. Προτεραιότητα (1-3)\nΕπιλογή: ");
                if (scanf("%d", &mode) != 1){
                    printf("Εσφαλμένη επιλογή. \n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF){}
                    break;
                }
                if(mode == 1){
                    char query[50];
                    printf("Εισαγωγή τίτλου: ");
                    if(scanf(" %49[^\n]", query) !=1){
                        printf("Εσφαλμένος τίτλος\n");
                        int ch;
                        while ((ch = getchar()) != '\n' && ch != EOF){}
                        break;
                    }
                     Node* found = searchByTitle(list, query);
                     if (found == NULL){
                        printf("Εργασία \"%s\" δεν βρέθηκε.\n", query);
                     }
                     else {
                        const Task* t = &found->task;
                        printf("Βρέθηκε [ID %d] %s | Προτεραιότητα: %d | Διάρκεια: %d λεπτά | Προθεσμία: %02d/%02d/%04d | Κατάσταση: %s\n",
                        t->id, t->title, t->priority, t->duration,
                        t->deadline.day, t->deadline.month, t->deadline.year, t->status);
                    }
                }
                     else if (mode == 2) {
                        int prio = 0;
                        printf("Εισαγωγή προτεραιότητας (1-3): ");
                        if (scanf("%d", &prio) != 1 || prio < 1 || prio > 3) {
                          printf("Εσφαλμένη προτεραιότητα.\n");
                          int ch;
                         while ((ch = getchar()) != '\n' && ch != EOF) {}
                         break;
                     }

                searchByPriority(list, prio);
                } else {
                     printf("Εσφαλμένη επιλογή αναζήτησης.\n");
                 }
             break;
            }
                
            case 10 :{
                displayUndoHistory(&undo);
                break;
            }
            case 11 :{
                clearUndoHistory(&undo);
                printf("Εκκαθάριση ιστορικού αναίρεσης.\n");
                break;
            }
                
            case 12 :{
                displayOverdueTasks(list);
                break;
            }
            case 13 :{
                renewDeadline(list);
                break;
            }
                
            case 14 :{
                if(list == NULL || list->head == NULL || list->size == 0){
                    printf("Δεν υπάρχουν εργασίες στην λίστα.\n");
                    break;
                }

                char confirm[16];
                printf("Διαγραφή ΟΛΩΝ τον εργασιών στην λίστα (δεν αναιρείται)? (y/n): ");
                if(scanf("%15s", confirm) != 1){
                    printf("Εσφαλμένη επιλογή.\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    break;
                }
                if(confirm[0] != 'y' && confirm[0] != 'Y'){
                    printf("Ακυρώθηκε.\n");
                    break;
                }

                int deleted_count = deleteOverdueTasks(list);
                printf("Διαγράφηκε(αν) %d εκπρόθεσμη(ες) εργασία(ες).\n", deleted_count);
                break;
            }
            case 15 :{
                if(list == NULL || list->head == NULL || list->size == 0){
                    printf("Δεν υπάρχουν εργασίες στην λίστα\n");
                    break;
                }

                int sub = 0;
                printf("Στατιστικά:\n");
                printf("1. Εργασία(ες) υψηλότερης προτεραιότητας\n");
                printf("2. Συνολικός εκτιμώμενος χρόνος\n");
                printf("3. Αριθμός εκπρόθεσμων εργασίων\n");
                printf("Επιλογή: ");
                if(scanf("%d", &sub) != 1){
                    printf("Εσφαλμένη επιλογή. \n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    break;
                }
                if (sub == 1){
                    displayHighestPriorityTask(list);
                }
                else if(sub == 2){
                    int total_time = getTotalEstimatedTime(list);
                    printf("Συνολικός εκτιμώμενος χρόνος: %d λεπτά.\n", total_time);
                }
                else if (sub == 3){
                    int overdue = countOverdueTasks(list);
                    printf("Εκπρόθεσμες εργασίες: %d.\n", overdue);
                }
                else{
                    printf("Εσφαλμένη επιλογή στατιστικών.\n");
                }
                break;
            }
            case 16 :{
                if(list == NULL){
                    printf("Η λίστα εργασιών δεν έχει αρχικοποιηθεί.\n");
                    break;
                }
                char filename[256];
                printf("Εισαγωγή ονόματος αρχείου για φόρτωση: ");
                if (scanf(" %255[^\n]", filename) != 1){
                    printf("Εσφαλμένο όνομα αρχείου.\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    break;
                }
                FILE* fp = fopen(filename, "r");
                if(fp == NULL){
                    printf("Σφάλμα: Δεν είναι δυνατό το άνοιγμα του αρχείου \"%s\".\n", filename);
                    break;
                }
                fclose(fp);

                freeTaskList(list);
                list = createTaskList();
                if (list == NULL){
                    printf("Σφάλμα: Αποτυχία κατανομής μνήμης\n");
                    break;
                }

                loadTasksFromFile(list, filename);
                list->current = list->head;

                clearUndoHistory(&undo);

                printf("Επιτυχής φόρτωση αρχείων απο \"%s\" (%d εργασία(ες)). \n",filename, list->size);
                break;
            }
            case 17 :{
                if(list == NULL){
                    printf("Η λίστα αρχείων δεν έχει αρχικοποιηθεί.\n");
                    break;
                }
                char filename[256];
                printf("Εισαγωγή ονόματος αρχείου για αποθήκευση: ");
                if(scanf(" %255[^\n]", filename) != 1){
                    printf("Εσφαλμένο όνομα αρχείου.\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    break;
                }
                saveToFile(list,filename);
                break;
            }
        
            default:
                break;
        }

    
    }

    freeTaskList(list);
    return 0;
}