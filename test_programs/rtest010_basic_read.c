/*
 * rtest010.c - basic read
 */
#include <stdio.h>
#include <stdlib.h>

#include "../io300.h"
#include "unit_tests.h"


int main() {
    test_init();

    // *** For this and all unit tests, assume CACHE_SIZE == 8 ***
    assert(CACHE_SIZE == 8);

    // Create and open a test file containing the string "hello world"
    struct io300_file* f = create_file_from_string(TEST_FILE, "heyheyheyheyhey");

    char* nine_bytes = malloc(9);
    char buffer1[] = "heyheyhey";
    assert(io300_read(f,nine_bytes, 9) == 9);
    assert(strncmp(nine_bytes, buffer1, 9) == 0);

    
    free(nine_bytes);
    // Close the file
    io300_close(f);
}
