
#include <stdlib.h>

#include "thingo.h"


void thingo_listo_free(struct thingo_listo *listo){
    while(listo){
        if(listo->thingo){
            thingo_cleanup(listo->thingo);
            free(listo->thingo);
        }
        struct thingo_listo *next = listo->next;
        free(listo);
        listo = next;
    }
}
