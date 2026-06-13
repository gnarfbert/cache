/*
 * rtest012.c - flushes to the file after we have reached the end of the cache.
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <unistd.h>

#include "unit_tests.h"
#include "../io300.h"


int main() {
    test_init();
    assert(CACHE_SIZE == 8);

    struct io300_file* f = create_empty_file(TEST_FILE);

    char contents[9] = {'h', 'e','l','l','o','t','i','m','!'}; // File data can be any bytes, not just characters!

    //Cache can only hold eight bytes so if we write the ninth byte we should flush.
    assert(io300_write(f, contents, 9) == 9);

    //At this point only hellotim should have been flushed
    check_file_matches_string(TEST_FILE, "hellotim");
    
    //Flushes when we close the file
    io300_close(f);

    check_file_matches_string(TEST_FILE, "hellotim!");
}