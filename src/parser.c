
#include <string.h>

#include "thingo.h"


struct thingo_parser_chunk {
    const char *data;
    size_t size;
    int i;
};



/* struct thingo_parser_frame */


static struct thingo_parser_frame *thingo_parser_frame_create(struct thingo_parser_frame *next){
    struct thingo_parser_frame *frame = calloc(1, sizeof(*frame));
    if(frame == NULL)return frame;
    frame->next = next;
    next->parent = frame;
    return frame;
}

static void thingo_parser_frame_free(struct thingo_parser_frame *frame){
    while(frame){
        struct thingo_parser_frame *next = frame->next;
        free(frame);
        frame = next;
    }
}


/* struct thingo_parser */


void thingo_parser_cleanup(struct thingo_parser *parser){
    struct thingo_parser_frame *frame = parser->frame;
    while(frame){
        struct thingo_parser_frame *next = frame->next;
        free(frame);
        frame = next;
    }
}

void thingo_parser_init(struct thingo_parser *parser){
    memset(parser, 0, sizeof(*parser));
}

static int thingo_parser_getc(struct thingo_parser *parser, struct thingo_parser_chunk *chunk){
    if(chunk->i >= chunk->size){
        return EOF;
    }
    char c = chunk->data[chunk->i];
    chunk->i++;
    if(c == '\n'){
        parser->col = 0;
        parser->row++;
    }else{
        parser->col++;
    }
    return c;
}

int thingo_parser_parse_chunk(struct thingo_parser *parser, const char *data, size_t size){
    /* Returns enum thingo_parser_error */

    struct thingo_parser_chunk chunk;
    chunk.data = data;
    chunk.size = size;
    chunk.i = 0;

    while(1){
        int c = thingo_parser_getc(parser, &chunk);
        if(c == EOF)break;
        if(c == '\0')return THINGO_PARSER_ERROR_NUL;

        if(parser->col == 0){
            if(c == '\n')continue;

            if(c == '['){
            }else if(c == ']'){
            }else if(c == '|'){
            }else if(c == ':'){
            }else if(c == '#'){
            }else{
                return THINGO_PARSER_ERROR_BAD_FIRST_CHAR;
            }
        }else{
        }
    }
    return THINGO_PARSER_ERROR_OK;
}

int thingo_parser_finish(struct thingo_parser *parser, struct thingo **thingo_ptr){
    /* Returns enum thingo_parser_error.
    If no error, moves parser->thingo to *thingo_ptr. */

    if(!parser->thingo){
        return THINGO_PARSER_ERROR_NOT_DONE;
    }

    /* TODO: check whether parser is "done", if not, error */

    *thingo_ptr = parser->thingo;
    parser->thingo = NULL; /* We are passing ownership of thingo to caller */

    return THINGO_PARSER_ERROR_OK;
}

