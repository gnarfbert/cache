Project 3: Caching I/O
======================

I implemented the cache utilzing a circular buffer that supports the following operations:

* Read
* Write
* Flush
* Open/Close

* dirty_cache, boolean that represents whether or not we have modified the cache.
* cache_ptr, a size_t number that represents the position (index) of where we are in the cache.
* valid_bytes, a size_t number that represents the number of bytes we were able to read from the file.
* absolute_pos, a size_t number that represents in the file where the cache begins.

## Design Overview

### Read

* `readc():` Reads one byte of data from the cache. Shifts the `size_t cache_ptr` down the cache, flushes the data in the cache to the a file when attempting to read past the end of the cache.

* `read():` Reads `sz` number of bytes from the cache. Shifts `size_t cache_ptr` down the cache, flushing when attempting to read past the end of the cache.

### Write

* `writec():` Writes one bye of data to cache. Shifts the `size_t cache_ptr` down the cache, flushes the data in the cache to the a file when attempting to read past the end of the cache. Fetches the next more bytes from the file after flushing. Handles writing past End-Of-File

* `write():` Writes `sz` number of bytes to the cache. Shifts the `size_t cache_ptr` down the cache, flushing the data in the cache to the file when attempting to write past the end of the cache. Handles writing past End-Of-File
