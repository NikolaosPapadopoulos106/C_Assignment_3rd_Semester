//ΑΝΑΣΤΑΣΙΟΣ ΚΟΝΤΟΣ
//ΝΙΚΟΛΑΟΣ ΠΑΠΑΔΟΠΟΥΛΟΣ

#include <stdio.h>
#include "defs.h"
#include "partB.c"
#include "partA.c"

int main(){
    Date today = getCurrentDate();
    int option = 1;
    while (option != 0){
        printf ("Διαχείριση εργασιών [Σήμερα: %02d/%02d/%04d]\n",  today.day, today.month, today.year);
        printf("1.Ολοκλήρωση τρέχουσας εργασίας\n");
        printf("2.Επόμενη εργασία\n");
        printf("3.Προηγούμενη εργασία\n");
        printf("4.Αναίρεση τελευταίας εργασίας (Undo)\n");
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
        printf("16.Φόρτωση απο αρχείο\n");
        printf("17.Αποθήκευση σε αρχείο\n");
        printf("0.Έξοδος\n");
        printf("Εισάγετε επιλογή: ");
        scanf("%d", &option);

        while (option <0 || option > 17){ 
            printf("Εσφαλμένη επιλογή, ξαναδοκιμάστε\n");
            printf("Εισάγετε επιλογή: ");
            scanf("%d", &option);
        }
        
        switch (option)
        { 
            case 0 :
                printf("Τερματισμός προγράμματος\nΚαλή Συνέχεια!!!\n");
                freeTaskList(list);
                list = NULL;
                return 0;
        
            case 1 :
                break;
            case 2 :
                break;
            case 3 :
                break;
            case 4 :
                break;
            case 5 :
                break;
            case 6 :
                break;
            case 7 :
                break;
            case 8 :
                break;
            case 9 :
                break;
            case 10 :
                break;
            case 11 :
                break;
            case 12 :
                break;
            case 13 :
                break;
            case 14 :
                break;
            case 15 :
                break;
            case 16 :
                break;
            case 17 :
                break;
        
            default:
                break;
        }

    
    }


    return 0;
}