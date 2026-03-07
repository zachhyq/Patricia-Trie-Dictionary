/**
 * linklist.c 
 * Contains logic for the linked list data structure.
 * 
 * linklist.c adapts code from "listops.c", a resource from
 * FoA written by Alistair Moffat: 
 * https://people.eng.unimelb.edu.au/ammoffat/ppsaa/c/listops.c
 * In particular,
 * make_empty_list()    ==>  make_new_list()
 * insert_at_tail() 
 * free_list()
 */


#include "linklist.h"
#include "record.h"
#include "search_output.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

/**
 * Make a new list_t instance by mallocing it and returning its pointer
 * Set head and tail to null and read in the CSV buffer/header line
 */
list_t* make_new_list(){
    
    list_t* res = (list_t*) malloc(sizeof(*res));
    assert(res);

    //Set the head and tail to NULL, haven't been made yet
    res->head = res->tail = NULL;

    //Read in the CSV's header and save it to the list's header as a record_t

    return res;
}

/**
 * Given a record_t pointer, make a new node to hold the record_t ptr, and 
 * add it to the end of the linked list. Update the list_t's tail ptr too.
 */
list_t* insert_at_tail(list_t* A, record_t* data){
    node_t* new = (node_t*)malloc(sizeof(*new));
    assert(new);
    
    new->next = NULL;
    new->record = data;

    //handle first insertion to the list_t
    if (A->tail == NULL){    
        A->head = A->tail = new;
        return A;
    }

    //there exists a node already. Just change last one
    A->tail->next = new;
    A->tail = new;
    return A;
}



/**
 * Search from head to tail of the list. Return a dynamically
 * allocated search_output_t object that holds matching records and num of comps
 */
search_output_t* search_list(list_t* A, char* key){
    search_output_t* res = new_search(key);
    
    node_t* curr = A->head; 
    int node_cmps = 0, bit_cmps=0, hits=0;

    //traverse from head to tail
    while (curr != NULL){
        node_cmps++;
        int n = cmp_record(curr->record, key);
        
        if (n > 0){ //Returns positive if there's a match
            bit_cmps += n;
            hits++;
            add_new_match(res, curr->record);
        } else {    //No match, add absolute value of n to bit_cmps
            bit_cmps -= n;
        }
        curr = curr->next;
    }
    
    update_cmps(res, bit_cmps, node_cmps);

    return res;
}


void free_list(list_t* A){
    //Freeing the list from head to tail. Move curr ahead, and free the prev.
    node_t *curr, *prev;
    curr = A->head;
    assert(curr);

    while (curr){
        prev = curr;
        curr = curr->next;
        
        free_record(prev->record);
        prev->record = NULL;

        free(prev);
        prev = curr;
    }

    //Set all list_t attrs to NULL
    A->head = A->tail = NULL;

    //Free the list itself
    free(A);
}


