
#include <stdlib.h>

#include "thingo.h"


void thingo_stringo_cleanup(struct thingo_stringo *stringo){
    free(stringo->own_data);
}

void thingo_stringo_init(struct thingo_stringo *stringo, const char *data){
    stringo->data = data;
    stringo->own_data = NULL;
}

void thingo_stringo_init_own(struct thingo_stringo *stringo, char *own_data){
    stringo->data = stringo->own_data = own_data;
}
