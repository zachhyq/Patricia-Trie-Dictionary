/**
 * ptree.c contains patricia trie implementation code.
 */
#include "ptree.h"
#include "bit.h"
#include "record.h"
#include "search_output.h"
#include <assert.h>
#include <stdio.h>
#include <limits.h>

/**
 * Create a patricia tree node. Fill in the key and key_len variables
 * Accepts an option record_t pointer to place as data
 */
pnode_t* make_pnode(char* key, int key_len, record_t* new){
    pnode_t* res = (pnode_t*) malloc(sizeof(*res));
    assert(res);

    res->stem = createStem(key, 0, key_len);
    assert(res->stem);

    res->stem_len = key_len;
    res->left0 = res->right1 = NULL;

    if (new == NULL){
        res->data = NULL;
        return res;
    }

    res->data = make_new_list();
    insert_at_tail(res->data, new);
    return res;
}

/**
 * Handle insertion to ptree. First check if it's there, then manage the
 * branching cases if necessary.
 */
pnode_t* insert_ptree(pnode_t* A, char* key, int key_len, record_t* new){

    //==Case 1:   Handle the empty node case 
    if (A == NULL){
        pnode_t* res = make_pnode(key, key_len, new);

        return res;

    }

    //Find how many comparisons
    int match_bits = cmp_key_stem(A->stem, A->stem_len, key, key_len);

    //==Case 2:   Handle we've matched to right node exactly ===================
    //  stem:   1111
    //  key:    1111
    if (match_bits == key_len && key_len == A->stem_len){

        if (A->data == NULL){
            A->data = make_new_list();
        }
        A->data = insert_at_tail(A->data, new);

        return A;
    }


    //==Case 3:   Stem is prefix of key ========================================
    //  stem:   11
    //  key:    11[0000]
    if (match_bits == A->stem_len && key_len > A->stem_len){

        int subkey_len = key_len - match_bits;
        char* subkey = createStem(key, match_bits, subkey_len);

        int start = getBit(subkey, 0);
        if (start == 0){
            A->left0 = insert_ptree(A->left0, subkey, subkey_len, new);
        } else {
            A->right1 = insert_ptree(A->right1, subkey, subkey_len, new);
        }
        free(subkey);
        return A;
    }

    //==Case 4:   Key is prefix of stem ========================================
    //  stem:   11[0000]
    //  key:    11
    if (match_bits == key_len && key_len < A->stem_len){
        
        int substem_len = A->stem_len - match_bits;
        char* substem = createStem(A->stem, match_bits, substem_len);

        
        //transfer parent substem's data and children to a new node
        pnode_t* tmp = make_substem_node(A, substem, substem_len);

        //Attach the substem to A
        int start = getBit(substem, 0);
        if (start == 0){
            A->left0 = tmp;
            A->right1 = NULL;
        } else {
            A->right1 = tmp;
            A->left0 = NULL;
        }

        //Repair A to match node as required by key
        reduce_stem_data(A, match_bits, new);
        free(substem);

        return A;
    }

    //==Case 5:   There is a mismatch within the stem and key ==================
    //  stem:   1100
    //  key:    1111
    if (match_bits < key_len){
    
    //Make the tmp substem to hold all prior characteristics of 
    //parent except the stem and stem_len
        int substem_len = A->stem_len - match_bits;
        char* substem = createStem(A->stem, match_bits, substem_len);
        pnode_t* tmp = make_substem_node(A, substem, substem_len);


        int subkey_len = key_len - match_bits;
        char* subkey = createStem(key, match_bits, subkey_len);


    //Now we change the childs of A ( main pnode)
        int start = getBit(key, match_bits);
        if (start == 0){
            A->right1 = tmp;
            A->left0 = insert_ptree(A->left0, subkey, subkey_len, new);
        } else {
            A->left0 = tmp;
            A->right1 = insert_ptree(A->right1, subkey, subkey_len, new);
        }

    //Fix A up 
        reduce_stem_data(A, match_bits, NULL);
        free(subkey);
        free(substem);

        return A;
    }
    return A;
}

/**
 * A stem has to have a portion of its suffix cut off. Return the new node
 * with the cutoff stem, and port the data and children over to it.
 */
pnode_t* make_substem_node(pnode_t* parent, char* substem, int substem_len){
    pnode_t* res = make_pnode(substem, substem_len, NULL);

    //Port over the parent node's children pointers
    res->left0 = parent->left0;
    res->right1 = parent->right1;
    parent->left0 = parent->right1 = NULL;

    //Port over parent's data
    if (parent->data != NULL){
        res->data = parent->data;
        parent->data = NULL;
    }
    return res;
}

/**
 * Stem has had its suffix split off. Now we update its length, char* stem,
 * and update the data found at its key (if any).
 */
void reduce_stem_data(pnode_t* parent, int match_bits, record_t* new){
    char* prev_stem = parent->stem;
    parent->stem_len = match_bits;
    parent->stem = createStem(parent->stem, 0, match_bits);
    free(prev_stem);

    if (new != NULL){
        parent->data = make_new_list();
        parent->data = insert_at_tail(parent->data, new);
    } else {
        parent->data = NULL;
    }
}

/**
 * Search function for patricia tree. Iterate over the bits of the key and
 * the stem of the current node. If a mismatch is found, do a closest match
 */
search_output_t* search_ptree(pnode_t* A, char* key, int key_len){
    //Initiate search_output struct
    search_output_t* res = new_search(key);
    res->str_cmps = 1;
    int i=0, bitcmps=0, nodecmps=0;

    pnode_t* curr = A;
    pnode_t* prev = NULL;

    while (curr != NULL){
        nodecmps++;
        for (int j=0; j<curr->stem_len; j++){
            if (i >= key_len){
                update_cmps(res, i, nodecmps);
                return res;
            }
            
            int key_bit = getBit(key, i);
            int stem_bit = getBit(curr->stem, j);

            //Mismatch, start closest match scan at this node.
            if (key_bit != stem_bit){
                res->found_matches = closest_match_scan(curr, key, key_len, &nodecmps);
                i++;
                update_cmps(res, i, nodecmps);
                return res;
            }

            i++;
        }
        //Possible exact match
        if (i == key_len){
            if (curr->data != NULL){
                res->found_matches = curr->data;
            } 
            update_cmps(res, i, nodecmps);
            return res;
        }
        //Key is longer than current 
        int next_bit = getBit(key, i);
        prev = curr;

        if (next_bit == 0) {
            curr = curr->left0;
        } else {
            curr = curr->right1;
        }
    }
    //Curr is NULL and we still haven't found, so fuzzy match on previous node.
    res->found_matches = closest_match_scan(prev, key, key_len, &nodecmps);
    update_cmps(res, i, nodecmps);
    return res;
}

/**
 * Run the recursive in-order traversal function and hold the variables they
 * access.
 */
list_t* closest_match_scan(pnode_t* A, char* key, int key_len, int* nodecmps){
    int score_to_beat = INT_MAX;
    list_t* res = NULL;
    explore_child(A, &score_to_beat, &res, key, strlen(key), nodecmps);
    // minus one for the over counting over the current node
    (*nodecmps)--;
    return res;
}

/**
 * In-Order traversal to explore all the children of a node and the node itself
 * Uses pointers to store the least editDistance and corresponding list of
 * results
 */
void explore_child(pnode_t* A, int* thresh,
         list_t** res, char* key, int key_len, int* nodecmps){
    //base case
    if (A == NULL){
        return;
    }


    explore_child(A->left0, thresh, res, key, key_len, nodecmps);

    //if data is present, check if is closest to key and save it, else go next
    if (A->data != NULL){
        char* comp_to = A->data->head->record->fields[EZI_ADD_INDEX];
        int comp_to_len = strlen(comp_to);
        int currDist = INT_MAX;
        currDist = editDistance(comp_to, key, comp_to_len, key_len);
        if (currDist < *thresh){
            //new closest found, update
            *thresh = currDist;
            *res = A->data;
        }
        (*nodecmps)++;
    }
    explore_child(A->right1, thresh, res, key, key_len, nodecmps);

}

/**
 * Post-order traversal to free the tree and its contents
 */
void delete_ptree(pnode_t* A){
    //base case
    if (A == NULL){
        return;
    }

    delete_ptree(A->left0);
    delete_ptree(A->right1);

    //free malloced parts in current node
    free(A->stem);
    if (A->data != NULL){
        free_list(A->data);
    }
    free(A);
}