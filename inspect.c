#include<stdio.h>
#include"arena.h"

#ifndef ARENA_H
#define ARENA_H
#endif /* ifndef ARENA_H */

#ifndef ARENA_IMPLEMENTATION
#define ARENA_IMPLEMENTATION
#endif /* ifndef ARENA_IMPLEMENTATION */

void handle_mem_to_char(void *mem){
    if(*(unsigned int *)mem <= 0x20 || *(unsigned int *)mem == 0x7f)
        printf(".");
    else
        printf("%c", *(char *)mem);
}
void print_mem(void* mem, size_t size){
    void *i;
    int j;
    printf("Addresses\t 00 01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 \tAscii\n\n");
    for(i = mem; i < (void *)((unsigned int *)mem+size); i+=0x10){
        printf("%p\t ", i);
        for(j = 0; j < 16; ++j){
            printf("%x ", *(unsigned int *)(i+j));
        }
        for(j = 0; j < 16; ++j){
            handle_mem_to_char(i+j);
        }
        printf("\n");
    }

}
int main(){
    int *array = malloc(10 * sizeof(int));
    for(int i = 0; i < 10; ++i){
        array[i] = i;
    }
    print_mem(array, 10);
}
