#ifndef _THINGO_H_
#define _THINGO_H_


#include <stdio.h>
#include <stdlib.h>


/* Enums */

enum thingo_typo {
    THINGO_TYPO_STRINGO,
    THINGO_TYPO_COMMENT,
    THINGO_TYPO_LISTO,
    THINGO_TYPOS
};

enum thingo_parser_error {
    THINGO_PARSER_ERROR_OK,
    THINGO_PARSER_ERROR_NUL, /* NUL bytes currently not allowed */
    THINGO_PARSER_ERROR_NOT_DONE, /* Caller tried to get thingos from parser partway through a listo, or partway through a line */
    THINGO_PARSER_ERROR_BAD_FIRST_CHAR, /* Invalid character in col 0 */
    THINGO_PARSER_ERRORS
};



/* Structs */

struct thingo_stringo {
    const char *data; /* Weak ref, NUL-terminated string, cannot be NULL. */
    char *own_data; /* Either NULL, or = .data */
};

struct thingo {
    int typo; /* enum thingo_typo */
    union {
        struct thingo_stringo stringo;
        struct {
            struct thingo_listo *listo;
            int n_nodes; /* Length of listo */
            int is_open; /* 1: open, 0: closed */

            /* Weak refs */
            struct thingo_listo *scrolled_to;
            int scrolled_to_n;
        } listo;
    } data;

    /* Weak refs */
    struct thingo *parent;
};

struct thingo_listo {
    struct thingo *thingo;
    struct thingo_listo *next; /* Singly-linked list */
};

struct thingo_parser {
    struct thingo_parser_frame *frame;
    struct thingo_parser_frame *free_frame; /* Instead of allocating new frames, can pop from this list */

    /* Tracking position within data parsed so far: */
    int pos; /* Position in bytes, starting from 0 */
    int row; /* Row, starting from 0 */
    int col; /* Column, starting from 0 */
};

struct thingo_parser_frame {
    struct thingo_listo *listo; /* List of thingos parsed by this frame */
    struct thingo_parser_frame *next; /* Singly-linked list */

    /* Weak refs */
    struct thingo_listo **listo_last; /* Originally &listo, then points to &node->next for last node of listo */
    struct thingo_parser_frame *parent;
};



/* Function prototypes */

/* thingo.c */
void thingo_cleanup(struct thingo *thingo);
void _thingo_print(struct thingo *thingo, FILE *file, int depth, const char *tab, int max_nodes);
void thingo_print(struct thingo *thingo, FILE *file);

/* stringo.c */
void thingo_stringo_cleanup(struct thingo_stringo *stringo);
void thingo_stringo_init(struct thingo_stringo *stringo, const char *data);
void thingo_stringo_init_own(struct thingo_stringo *stringo, char *own_data);

/* listo.c */
void thingo_listo_free(struct thingo_listo *listo);

/* parser.c */
void thingo_parser_cleanup(struct thingo_parser *parser);
void thingo_parser_init(struct thingo_parser *parser);
int thingo_parser_parse_chunk(struct thingo_parser *parser, const char *data, size_t size);
int thingo_parser_finish(struct thingo_parser *parser, struct thingo **thingo_ptr);

#endif