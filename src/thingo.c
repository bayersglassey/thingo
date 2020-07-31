
#include <stdlib.h>

#include "thingo.h"


void thingo_cleanup(struct thingo *thingo){
    switch(thingo->typo){
        case THINGO_TYPO_STRINGO:
        case THINGO_TYPO_COMMENT:
            thingo_stringo_free(thingo->data.stringo);
            break;
        case THINGO_TYPO_LISTO:
        case THINGO_TYPO_DICTO:
            thingo_listo_free(thingo->data.listo);
            break;
        default: break;
    }
}

