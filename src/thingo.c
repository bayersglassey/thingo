
#include <stdio.h>
#include <stdlib.h>

#include "thingo.h"


void thingo_cleanup(struct thingo *thingo){
    switch(thingo->typo){
        case THINGO_TYPO_STRINGO:
        case THINGO_TYPO_COMMENT:
            thingo_stringo_cleanup(&thingo->data.stringo);
            break;
        case THINGO_TYPO_LISTO:
            thingo_listo_free(thingo->data.listo.listo);
            break;
        default: break;
    }
}

void _thingo_print(struct thingo *thingo, FILE *file, int depth, const char *tab, int max_nodes){
    for(int i = 0; i < depth; i++){
        fputs(tab, file);
    }
    if(thingo == NULL){
        fprintf(file, "0\n");
        return;
    }
    switch(thingo->typo){
        case THINGO_TYPO_STRINGO:
        case THINGO_TYPO_COMMENT:
            fprintf(file, "%c%s\n",
                thingo->typo == THINGO_TYPO_COMMENT? '#': ',',
                thingo->data.stringo.data);
            break;
        case THINGO_TYPO_LISTO: {
            int is_open = thingo->data.listo.is_open;
            putc(is_open? '-': '+', file);
            putc('[', file);

            int scrolled_to_n = thingo->data.listo.scrolled_to_n;
            if(scrolled_to_n){
                fprintf(file, "%i/", scrolled_to_n);
            }

            fprintf(file, "%i]\n", thingo->data.listo.n_nodes);

            if(is_open){
                int n_nodes_printed = 0;
                struct thingo_listo *listo = thingo->data.listo.listo;
                while(listo){
                    if(n_nodes_printed >= max_nodes){
                        for(int i = 0; i < depth; i++){
                            fputs(tab, file);
                        }
                        fprintf(file, "...\n");
                        break;
                    }
                    _thingo_print(listo->thingo, file, depth+1, tab, max_nodes);
                    listo = listo->next;
                    n_nodes_printed++;
                }
            }

            break;
        }
        default:
            fprintf(file, "?\n");
            break;
    }
}

void thingo_print(struct thingo *thingo, FILE *file){
    _thingo_print(thingo, file, 0, "    ", 20);
}

