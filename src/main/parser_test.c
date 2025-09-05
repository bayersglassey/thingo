
#include <stdio.h>
#include <string.h>

#include "thingo.h"


int get_thingos_from_chunks(const char **chunks, struct thingo_listo **thingos_ptr){
    /*
    chunks:
        NULL-terminated array of NUL-terminated strings.
        We parse them as if they were joined into one big string, separated by newlines.

    Returns enum thingo_parser_error.
    If no error, sets *thingos_ptr (which caller is expected to free using thingo_listo_free). */

    int error = THINGO_PARSER_ERROR_OK;

    struct thingo_parser parser;
    thingo_parser_init(&parser);

    for(const char *chunk = *chunks; chunk; chunks++){
        error = thingo_parser_parse_chunk(&parser, chunk, strlen(chunk));
        if(error)goto done;
        error = thingo_parser_parse_chunk(&parser, "\n", 1);
        if(error)goto done;
    }

    error = thingo_parser_finish(&parser, thingos_ptr);

    done:
    thingo_parser_cleanup(&parser);
    return error;
}


static void print_thingos(struct thingo_listo *thingos, FILE *file){
    while(thingos){
        thingo_print(thingos[0]->thingo, file);
        thingos = thingos->next;
    }
}


int main(){
    static const char *chunks[] = {
        ",1\n"
        ",2 Hello!\n"
        ",3",
        "    [*",
        "        #A list", " of documents",
        "        ", "[",
        "            ,title",
        "            ,My Document",
        "            ,contents",
        "            ,Not much",
        "        ]",
        "        [", "*",
        "            #This one is already open!",
        "            ,title",
        "            ,Another Document",
        "            ,contents",
        "            [",
        "                ,Line 1.",
        "                ,Line 2.",
        "            ]",
        "        ]",
        "    ]",
        ",Bonus thing",
        NULL
    };

    struct thingo_listo *thingos;
    int error = get_thingos_from_chunks(chunks, &thingos);
    if(error){
        fprintf(stderr, "Couldn't get thingos from chunks! Error code: %i\n", error);
        return 1;
    }

    print_thingos(thingos, stdout);

    return 0;
}

