
#include <stdio.h>

#include "../thingo.h"


void print_help(const char *script_name){
    fprintf(stderr, "Usage: %s FILENAME\n", script_name);
}


int thingo_handle_file(const char *filename){
    FILE *file = fopen(filename, "r");
    if(!file){
        perror("fopen");
        fprintf(stderr, "Couldn't open file: %s\n", filename);
        return 1;
    }


    if(fclose(file)){
        perror("fclose");
        fprintf(stderr, "Couldn't close file: %s\n", filename);
        return 1;
    }

    return 0;
}


int main(int n_args, char **args){
    if(n_args != 2){
        print_help(args[0]);
        return 1;
    }

    return thingo_handle_file(args[1]);
}
