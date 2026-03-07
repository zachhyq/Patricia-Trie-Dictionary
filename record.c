/**
 * record.c contains functions for creating new record_t objects, reading
 * from CSV file input, comparing record and key, and freeing record_t instances
 */
#include "record.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "bit.h"


/**
 * Receives file pointer and returns a ptr to a newly allocated record_t that
 * has been filled with the latest CSV line.
 * Returns NULL if there are no more lines in csv
 */
record_t* new_record(FILE* fp){
    record_t* res = (record_t*) malloc(sizeof(*res));
    assert(res);

    int status = read_csv_line(fp, res);
    
    if(status == EXIT_FAILURE){
        free(res);
        return NULL;
    }
    return res;

}

/**
 * Receives file pointer and pointer to a record_t
 * Fills all 35 fields in the record_t and returns EXIT_SUCCESS/FAILURE 
 * as status of the read operation
 */
int read_csv_line(FILE* fp, record_t* A){
    //Fetch the whole line
    char csvline[MAX_CSV_LINE_LEN + 1];
    if(fgets(csvline, sizeof(csvline), fp) == NULL){
        return EXIT_FAILURE;
    }


    int strIndex = 0;
    for (int i=0; i<NUM_FIELDS; i++){

        char* field = (char*) malloc((MAX_STR_LEN+1)* sizeof(*field));
        assert(field);
        int fieldIndex = 0;

        //Add char from csvline to field string until stop is encountered
        while (csvline[strIndex] != ',' && csvline[strIndex] != '\n'){
            field[fieldIndex] = csvline[strIndex];
            fieldIndex++;
            strIndex++;
        }
        field[fieldIndex] = NULL_TERMINATOR;
        strIndex++;

        //shrink the field string's size to what's required ('\0' too)
        int req_len = strlen(field);
        field = realloc(field, req_len+1);
        assert(field);

        A->fields[i] = field;
    }
    return EXIT_SUCCESS;
}



/**
 * Compare the record with the key using the EZI_ADD field
 * If not a match, return -1 * no.Comparisons
 * If is a match, return n = total comparisons
 * Varying lengths are handled by the presence of '\0' to result in mismatch
 */
int cmp_record(record_t* A, char* key){
    int n = strlen(A->fields[EZI_ADD_INDEX])+1;
    int i, a, b;
    for (i=0; i<n*BITS_PER_BYTE; i++){
        a = getBit(A->fields[EZI_ADD_INDEX], i);
        b = getBit(key, i);
        if (a!=b){
            return (-1*(i+1));
        }
    }
    //Reached the end without any mismatch
    return n * BITS_PER_BYTE;
}

/**
 * Print out the csv fields after there's been a match of record and key
 * Use the buffer for the field_names and curr for the record-specific info
 */
void print_record(FILE* fp_out, record_t* buffer, record_t* curr){
    fprintf(fp_out, "--> ");
    for (int i=0; i<NUM_FIELDS-2;i++){
        fprintf(fp_out, "%s: %s || ", buffer->fields[i], curr->fields[i]);
    }

    //handle conversion to 5 dec point long double of fields 34 and 35 (x,y)
    for (int i=NUM_FIELDS-2; i<NUM_FIELDS; i++){
        fprintf(fp_out, "%s: %.5Lf || ",
             buffer->fields[i], strtold(curr->fields[i], NULL));
    }
    fprintf(fp_out, "\n");
}



/**
 * Frees all the strings within the fields array of a record
 * Also frees the malloced struct itself too
 */
void free_record(record_t* curr){
    for (int i=0; i<NUM_FIELDS; i++){
        free(curr->fields[i]);
        curr->fields[i] = NULL;
    }
    free(curr);
}


