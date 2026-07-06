#pragma once
#include <stdalign.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/mman.h>
#include <stdbool.h>
typedef   struct  Header
{
    alignas(16) struct Header *next;
    size_t size;
} Header;

void *my_alloc(size_t n);
void my_free(void *ptr);
Header *morecore(size_t nunits);
int free_cores();
void print_debug();
