/*
 * rtest008.c - basic seek. Makes a seek call into the range of the cache.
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

    //Creates a file to write into.
    struct io300_file* f = create_file_from_string(TEST_FILE, "heyheyi");

    int seek_offset = io300_seek(f, 4); 
    assert(seek_offset == 4);

    char ch1 = io300_readc(f);
    assert(ch1 == 'e');

    int ch2 = io300_writec(f, '!');
    assert(ch2 == '!');

    io300_close(f);

    check_file_matches_string(TEST_FILE, "heyhe!i");
}