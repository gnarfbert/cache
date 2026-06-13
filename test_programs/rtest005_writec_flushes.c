/*
 * rtest005.c - writec all eight bytes then makes a readc call to see if it flushes and fetches
 * test that writec does not move the cache ptr after it flushes.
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

    struct io300_file* f = create_file_from_string(TEST_FILE, "hello world test");

    char contents[8] = {'a', 'a', 'a' , 'a', 'a', 'a', 'a', 'a'}; 

    for(int i = 0; i < 8; i++) {
	io300_writec(f, contents[i]); //Writes the eight bytes to the cache
    }
    //Flushes the cache:
    int c0 = io300_writec(f, 'a');


    //Reads the next character after the eight bytes
    char c1 = io300_readc(f);
    char c2 = io300_readc(f);
    char c3 = io300_readc(f);
    

    //Tests 
    assert(c0 == 'a');
    assert(c1 == 'l');
    assert(c2 == 'd');
    assert(c3 == ' ');

    // Checks that the write calls has been sucessfully flushed to the file.
    check_file_matches_string(TEST_FILE, "aaaaaaaarld test");

    io300_close(f);
}