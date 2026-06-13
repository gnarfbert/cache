/*
 * rtest004.c - basic writec to see if it flushes after the cache is full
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

    char contents[9] = {'h', 'e','l','l','o','t','i','m'}; // File data can be any bytes, not just characters!

    for(int i = 0; i < 8; i++) {
	io300_writec(f, contents[i]); //Writes the eight bytes to the cache
    }

    io300_writec(f, '!'); // Makes one more writec call to check that we flush properly 
    
    check_file_matches_string(TEST_FILE, "hellotim");

    io300_close(f);
}