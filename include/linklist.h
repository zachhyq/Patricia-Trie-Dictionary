/**
 * linklist.h provides constants, typedef of structs, and function prototypes
 * written and used in the linklist.c file
 */
#ifndef LINKLIST_H
#define LINKLIST_H

#include "record.h"


//constants
#define NUM_FIELDS 35

typedef struct search_output search_output_t;

//struct for singly linked list node. 
typedef struct node node_t;



struct node {
    record_t* record;
    node_t* next;
};

//struct for list_t object
typedef struct list {
    node_t* head;
    node_t* tail;
} list_t;

//function prototypes
list_t* make_new_list();
list_t* insert_at_tail(list_t* A, record_t* data);
search_output_t* search_list(list_t* A, char* key);
void free_list(list_t* A);


#endif