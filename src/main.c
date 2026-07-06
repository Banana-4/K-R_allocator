#include "../include/allocator.h"
#include <stdio.h>

int main()
{
    char* string = my_alloc(sizeof(char) * 10);
    for (int i = 0; i < 9; ++i)
        string[i] = 'a';
    string[9] = '\0';
    printf("%s\n", string);
    my_free(string);
    print_debug();
    if(free_cores() == -1)
        printf("Error freeing\n");
}
