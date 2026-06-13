/*
 * rtest011.c - read past EOF 
 */
#include <stdio.h>
#include <stdlib.h>

#include "../io300.h"
#include "unit_tests.h"


int main() {
    test_init();

    // *** For this and all unit tests, assume CACHE_SIZE == 8 ***
    assert(CACHE_SIZE == 8);

    // Create and open a test file containing the string "hi"
    struct io300_file* f = create_file_from_string(TEST_FILE, "hi");
    
    char eight_bytes1[8];
    char buffer1[] = "hi";

    //checks to see that read returns only 2 bytes read since the third byte is past EOF
    assert(io300_read(f,eight_bytes1, 8) == 2);
    assert(strncmp(eight_bytes1, buffer1, 8) == 0);
    
    // Close the file
    io300_close(f);

    check_file_matches_string(TEST_FILE, "hi");

}
