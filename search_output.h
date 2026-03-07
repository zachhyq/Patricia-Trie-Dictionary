/**
 * search_output.h contains struct definition and function prototypes for the 
 * search_output.c file
 */
#ifndef SEARCH_OUTS
#define SEARCH_OUTS

#include "record.h"

//avoid circular implementation (link list returns search_output which has ll..)
typedef struct list list_t;

//struct for the return value of search queries
typedef struct search_output{
    list_t* found_matches;
    int num_bit_cmps;
    int node_cmps;
    int str_cmps;
    char* key;
} search_output_t;

//function prototypes
search_output_t* new_search(char* search_key);
search_output_t* add_new_match(search_output_t* A, record_t* next_match);
search_output_t* update_cmps(search_output_t* A, int bits, int nodes);
void print_search_res(search_output_t* A, record_t* buffer, FILE* fp_out);
void free_search_result(search_output_t* A);

#endif