# Classic K&R Memory Allocator 1978

## About
This an implementation of the allocator found in chapter 8 of K&R C Programing Language 1978 edition.
The allocator is implemented as a cyclical list of free memory blocks. 

## Requirements:
1. gcc compiler

## How to use:
Open the project directory in the terminal and than run:
``` bash
  gcc -o test src/allocator.c src/main.c
  ./test
```
