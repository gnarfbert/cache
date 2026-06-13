/*
 * rtest001.c - readc beyond EOF/readc reads from empty file.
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
    struct io300_file* f = create_file_from_string(TEST_FILE, "hi");
    

    // Do some readc operations
    char c1 = io300_readc(f);
    char c2 = io300_readc(f);
    int c3 = io300_readc(f);

    // Make sure the results from readc are what we expect
    assert(c1 == 'h');
    assert(c2 == 'i');
    assert(c3 == -1);

    // Close the file
    io300_close(f);

    // Make sure the input file wasn't modified
    // (In tests using write/writec, you can use this to assert that the file contains specific data)
    check_file_matches_string(TEST_FILE, "hi");

    struct io300_file* g = create_empty_file(TEST_FILE);

    int ch4 = io300_readc(g);
    
    assert(ch4 == -1);

    io300_close(g);


    return 0;
}
