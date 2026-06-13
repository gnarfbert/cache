/*
 * rtest007.c - Complex writec and readc. Writec to empty file eight times then we try to readc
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

    char c1 = io300_readc(f);
    char c2 = io300_readc(f);
    char c3 = io300_readc(f);
    char c4 = io300_readc(f);
    char c5 = io300_readc(f);
    char c6 = io300_readc(f);
    char c7 = io300_readc(f);

    assert(c1 == 'h');
    assert(c2 == 'e');
    assert(c3 == 'y');
    assert(c4 == 'h');
    assert(c5 == 'e');
    assert(c6 == 'y');
    assert(c7 == 'i');
    
    io300_writec(f, '!');

    int c8 = io300_writec(f, '?');

    assert(c8 == '?');

    check_file_matches_string(TEST_FILE, "heyheyi!");

    io300_close(f);
}