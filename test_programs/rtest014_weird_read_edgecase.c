/*
 * rtest001.c - basic readc 1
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
    struct io300_file* f = create_file_from_string(TEST_FILE, "hhhhhhhh");
    struct io300_file* g = create_empty_file(TEST_FILE_2);
    off_t filesize = io300_filesize(f);
    for (int i =0; i < filesize; i++) {
        int ch = io300_readc(f);
        if(ch == -1) {
            assert(2==1);
        }
    }

    // Close the file
    io300_close(f);

    io300_close(g);
    // Make sure the input file wasn't modified
    // (In tests using write/writec, you can use this to assert that the file contains specific data)
    check_file_matches_string(TEST_FILE, "hhhhhhhh");

    return 0;
}
