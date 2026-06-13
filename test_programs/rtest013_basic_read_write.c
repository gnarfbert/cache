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

    struct io300_file* f = create_file_from_string(TEST_FILE, "heyheyheyheyheyhey");


    char two_byte_buffer[] = {'d', 'a'};
    assert(io300_write(f, two_byte_buffer, 2) == 2);

    char read_buffer[9];
    assert(io300_read(f,read_buffer, 9) == 9);

    //Checks that when we read past the cache size, read flushes before trying to fetch the next eight bytes.
    check_file_matches_string(TEST_FILE,"dayheyheyheyheyhey");


    io300_close(f);
}