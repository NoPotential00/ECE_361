# Homework 9: Hash table

On Linux, install GCC and GNU Make. Run `make` to build the tests, `make test` to run them, `make memcheck` to run them with address and undefined-behavior sanitizers, and `make clean` to remove the executable. The memcheck target requires sanitizer support in the compiler and runtime.

With 1000 buckets, multiples of 10 use only 100 bucket indices, so 1000 distinct keys produce 10 nodes per used bucket. With 1009 buckets, 10 and 1009 are relatively prime, so the first 1000 multiples of 10 have distinct remainders.
