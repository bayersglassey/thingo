#ifndef _THINGO_H_
#define _THINGO_H_


#define THINGO_STRINGO_MAX_LENGTH 500

struct thingo;
struct thingo_stringo;
struct thingo_listo;


/* Enums */

enum thingo_typo {
    THINGO_TYPO_DUNNO,
    THINGO_TYPO_STRINGO,
    THINGO_TYPO_COMMENT,
    THINGO_TYPO_LISTO,
    THINGO_TYPO_DICTO,
    THINGO_TYPOS
};

enum thingo_state {
    THINGO_STATE_OPEN,
    THINGO_STATE_CLOSED,
    THINGO_STATES
};


/* Structs */

struct thingo {
    int typo; /* enum thingo_typo */
    union {
        struct thingo_stringo *stringo;
        struct thingo_listo *listo;
    } data;
    int state; /* enum thingo_state */

    /* Weak refs */
    struct thingo *parent;
    struct thingo_listo *scrolled_to;
    int scrolled_to_n;
};

struct thingo_stringo {
    const char *data; /* NUL-terminated string, cannot be NULL. Max length is THINGO_STRINGO_MAX_LENGTH. */
    char *own_data; /* Either NULL, or = .data */
    struct thingo_stringo *next; /* Singly-linked list */
};

struct thingo_listo {
    struct thingo thingo;
    struct thingo_listo *next; /* Singly-linked list */
};


/* Function prototypes */

/* thingo.c */
void thingo_cleanup(struct thingo *thingo);

/* stringo.c */
void thingo_stringo_free(struct thingo_stringo *stringo);
int thingo_stringo_eq(struct thingo_stringo *stringo1, struct thingo_stringo *stringo2);
struct thingo_stringo *thingo_stringo_from_data(const char *data);
struct thingo_stringo *thingo_stringo_from_own_data(char *own_data);

/* listo.c */
void thingo_listo_free(struct thingo_listo *listo);

#endif