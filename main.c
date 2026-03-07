/**
 * main.c for ADS Assignment 1
 */

#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "linklist.h"
#include "record.h"
#include "search_output.h"
#include "ptree.h"

//constants
#define DICT_MODE 1
#define INPUT_INDEX 2
#define OUTPUT_INDEX 3
#define MAX_STR_LEN 127
#define NULL_TERMINATOR '\0'
#define READ "r"
#define WRITE "w"


/**
 * Main function calls for the different functions in the supporting 
 * header files to run the program. Handles file open and closing, as well as
 * the while loop for user input.
 * Then frees and closes everything.
 * CL input is ./dict2 2 input.txt output.txt
 */
int main(int argc, char** argv){
    char* mode = argv[DICT_MODE];

    //====== Make the dict =================
    FILE* fp_in = fopen(argv[INPUT_INDEX], READ);
    assert(fp_in);

    record_t* header = new_record(fp_in);

    pnode_t* dict2 = NULL;
    record_t* new = new_record(fp_in);
    while (new != NULL){
        int new_len = strlen(new->fields[EZI_ADD_INDEX]);
        new_len += 1;
        new_len *= BITS_PER_BYTE;
        char* key = strdup(new->fields[EZI_ADD_INDEX]);
        assert(key);
        dict2 = insert_ptree(dict2, key, new_len, new);
        free(key);
        //Fetch the next record in the CSV if it exists
        new = new_record(fp_in);
    }



    fclose(fp_in);
    fp_in = NULL;

    
    //====== Loop For Searches =============
    FILE* fp_out = fopen(argv[OUTPUT_INDEX], WRITE);
    assert(fp_out);

    char key[MAX_STR_LEN+1];
    while (fgets(key, MAX_STR_LEN, stdin) != NULL) {

        //format key to replace the ending newline char
        int len = strlen(key);
        key[len-1] = NULL_TERMINATOR;


        //Get the search results stored as search_output_t and print
        search_output_t* res = search_ptree(dict2, key, (len)*BITS_PER_BYTE);
        assert(res);
        print_search_res(res, header, fp_out);
        free(res);
    }

    // //====== Wrap up =======================
    
    fclose(fp_out);
    fp_out = NULL;
    delete_ptree(dict2);
    free_record(header);
    dict2 = NULL;
    return EXIT_SUCCESS;
}