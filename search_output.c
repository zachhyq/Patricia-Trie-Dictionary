/**
 * search_output.c implements functions to use the return struct of
 * search_output_t, returned by search function. Includes, creating new struct,
 * adding new matches to linklist, printing query info, 
 * and freeing the struct + contents
 */

#include "search_output.h"
#include "linklist.h"
#include <stdio.h>
#include "record.h"
#include <assert.h>

/**
 * Instantiate a new search_output_t instance.
 */
search_output_t* new_search(char* search_key){
    search_output_t* res = (search_output_t*)malloc(sizeof(*res));
    assert(res);

    res->key = search_key;
    res->found_matches = NULL;
    res->str_cmps = res->node_cmps = res->num_bit_cmps = 0;

    return res;
}

/**
 * Add new result to the linked list of results, or create linked list if not
 * already there.
 */
search_output_t* add_new_match(search_output_t* A, record_t* next_match){

    if (A->found_matches == NULL){
        A->found_matches = make_new_list();
    }
    A->found_matches = insert_at_tail(A->found_matches, next_match);
    
    return A;

}

/**
 * Update the number of required bit and node comparisons.
 * Clean up the array and shrink it down to required size using realloc if need
 */
search_output_t* update_cmps(search_output_t* A, int bits, int nodes){
    A->num_bit_cmps = bits;
    A->node_cmps = nodes;

    return A;
}

/**
 * Print out the matches to file, and the comp results to stdout
 */
void print_search_res(search_output_t* A, record_t* buffer, FILE* fp_out){
    fprintf(fp_out, "%s\n", A->key);
    int num_matched = 0;
    if (A->found_matches != NULL){
        node_t* curr = A->found_matches->head;
        while (curr != NULL){
            print_record(fp_out, buffer, curr->record);
            curr = curr->next;
            num_matched++;
        }
    } 

    if (num_matched == 0){
        fprintf(fp_out, "%s\n", "NOTFOUND");
    }

    printf("%s --> %d records found - comparisons: b%d n%d s%d\n", 
        A->key, num_matched, A->num_bit_cmps, A->node_cmps, A->str_cmps);
}

/**
 * Free linked list data inside the search_output_t struct
 * ONLY USE FOR LINKEDLIST DICTIONARIES!
 */
void free_search_result(search_output_t* A){
    //Want to free linklist but not the records inside
    if (A->found_matches != NULL){
        node_t *curr, *prev;
        curr = A->found_matches->head;
        assert(curr);

        while (curr){
            prev = curr;
            curr = curr->next;
            free(prev);
            prev = curr;
        }
    }

    free(A->found_matches);
    free(A);
}