/*
 * rtest008.c - complex seek. seek beyond the range stored in the cache.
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
    struct io300_file* f = create_file_from_string(TEST_FILE, "heyheyidontlikemilk");

    char ch1 = io300_readc(f);
    assert(ch1 == 'h');

    //Seeks to the absolute position index 12
    int seek_bytes = io300_seek(f,12);
    assert(seek_bytes == 12);


    char ch2 = io300_readc(f);
    assert(ch2 == 'i');


    char ch3 = io300_writec(f, 'c');
    assert(ch3 == 'c');

    char ch4 = io300_writec(f, 'c');
    assert(ch4 == 'c');
    char ch5 = io300_writec(f, 'c');
    assert(ch5 == 'c');
    char ch6 = io300_writec(f, 'c');
    assert(ch6 == 'c');
    char ch7 = io300_writec(f, 'c');
    assert(ch7 == 'c');
    char ch8 = io300_writec(f, 'c');
    assert(ch8 == 'c');

    io300_close(f);

    check_file_matches_string(TEST_FILE, "heyheyidontlicccc");

}