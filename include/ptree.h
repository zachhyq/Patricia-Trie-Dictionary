/**
 * ptree.h contains struct definition for patricia tree node and the function
 * prototypes for ptree interactions
 */
#ifndef PTREE_H
#define PTREE_H

#include "linklist.h"
#include "record.h"

typedef struct pnode pnode_t;


//struct for patricia tree node
struct pnode {
    char* stem;
    int stem_len;
    list_t* data;
    pnode_t* left0;
    pnode_t* right1;
};


//prototypes
pnode_t* make_pnode(char* key, int key_len, record_t* new);
pnode_t* insert_ptree(pnode_t* A, char* key, int key_len, record_t* new);
pnode_t* make_substem_node(pnode_t* parent, char* substem, int substem_len);
void reduce_stem_data(pnode_t* parent, int match_bits, record_t* new);
search_output_t* search_ptree(pnode_t* A, char* key, int key_len);
list_t* closest_match_scan(pnode_t* A, char* key, int key_len, int* nodecmps);
void explore_child(pnode_t* A, int* thresh,
         list_t** res, char* key, int key_len, int* nodecmps);
void delete_ptree(pnode_t* A);



#endif