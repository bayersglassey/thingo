
#include <stdlib.h>

#include "thingo.h"


void thingo_stringo_free(struct thingo_stringo *stringo){
    while(stringo){
        free(stringo->own_data);
        struct thingo_stringo *next = stringo->next;
        free(stringo);
        stringo = next;
    }
}

int thingo_stringo_eq(struct thingo_stringo *stringo1, struct thingo_stringo *stringo2){
    /* If either stringo is NULL, both must be NULL */
    if(stringo1 == NULL || stringo2 == NULL)return stringo1 == stringo2;

    const char *data1 = stringo1->data;
    const char *data2 = stringo2->data;
    while(1){
        /* If string data differs, stringos are unequal */
        if(data1[0] != data2[0])return 0;

        /* Advance to next character... */
        data1++;
        data2++;

        /* If at end of a stringo's data, switch to next element of stringo's linked list */
        if(*data1 == '\0'){
            stringo1 = stringo1->next;
            data1 = stringo1->data;
        }
        if(*data2 == '\0'){
            stringo2 = stringo2->next;
            data2 = stringo2->data;
        }

        /* If either stringo is NULL, both must be NULL */
        if(stringo1 == NULL || stringo2 == NULL)return stringo1 == stringo2;
    }
}

struct thingo_stringo *thingo_stringo_from_data(const char *data){
    struct thingo_stringo *stringo = calloc(1, sizeof(*stringo));
    if(!stringo)return NULL;
    stringo->data = data;
    return stringo;
}

struct thingo_stringo *thingo_stringo_from_own_data(char *own_data){
    struct thingo_stringo *stringo = calloc(1, sizeof(*stringo));
    if(!stringo)return NULL;
    stringo->data = stringo->own_data = own_data;
    return stringo;
}
