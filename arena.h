/* Single file arena allocator implemantation */
#ifndef ARENA_H

#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>

struct Block{
    void *base_ptr;
    uint16_t size;
    struct Block* next_block;
};

struct Arena{
    void *base;
    uint16_t reserved_size;
    uint16_t used_size;
    Block *allocated_block;
};

#endif //ARENA_H

Arena *init_arena(size_t size){
    Arena *arena;
    if((arena = (Arena *)malloc(sizeof(Arena))) == NULL){
        fprintf(stderr, "Malloc returned a NULL pointer for the arena\n");
        exit(1);
    }
    void *p;
    if((p = malloc(size)) == NULL){
        fprintf(stderr, "Malloc returned a NULL pointer for reserved block\n");
        exit(1);
    }
    arena->base = p;
    arena->reserved_size = size;
    arena->used_size = 0;
    arena->allocated_block = NULL;
    return arena;
}
//allocate_block()
//reset_arena()
//free_arena()
#ifdef ARENA_IMPLEMENTATION
#endif //ARENA_IMPLEMENTATION
