/**
 * record.h contains the constants, structs and function prototypes that are
 * written and for use in the record.c file
 */
#ifndef RECORD_H
#define RECORD_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bit.h"


//constants
#define NUM_FIELDS 35
#define MAX_STR_LEN 127
#define MAX_CSV_LINE_LEN 511
#define EZI_ADD_INDEX 1
#define NULL_TERMINATOR '\0'


/**
 * Reading all the fields as strings, as written in specs
 * Convert x and y (33, 34) to long double type using strtold() later
 */
typedef struct {
    char* fields[NUM_FIELDS];
} record_t;

//function prototypes
record_t* new_record(FILE* fp);
int read_csv_line(FILE* fp, record_t* A);
void print_record(FILE* fp_out, record_t* buffer, record_t* curr);
void free_record(record_t* curr);
int cmp_record(record_t* A, char* key);


#endif