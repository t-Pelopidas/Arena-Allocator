/* Single file arena allocator implemantation */
#ifndef ARENA_H

#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>

struct Block{
    void *base_ptr;
    // end_ptr = next_block - 1
    uint16_t size;
    struct Block* next_block;
    //
};

struct Arena{
    void *base;
    void *tail;
    uint16_t reserved_size;
    uint16_t commited_size;
    struct Block *allocated_block;
};

struct Arena *init_arena(size_t size);
//free_block();
void reset_arena(struct Arena *arena);
void free_arena(struct Arena *arena);

#endif //ARENA_H

//#ifdef ARENA_IMPLEMENTATION
struct Arena *init_arena(size_t size){
    struct Arena *arena;
    if((arena = (struct Arena *)malloc(sizeof(struct Arena))) == NULL){
        fprintf(stderr, "Malloc returned a NULL pointer for the arena\n");
        exit(1);
    }
    void *p;
    if((p = malloc(size)) == NULL){
        fprintf(stderr, "Malloc returned a NULL pointer for reserved block\n");
        exit(1);
    }
    arena->base = p;
    arena->tail = (void *)((unsigned int *)arena->base + 1);
    arena->reserved_size = size;
    arena->commited_size = 0;
    arena->allocated_block = NULL;
    return arena;
}
// struct Block *allocate_block(struct Arena *arena, size_t size){
//     if(arena->allocated_block != NULL){
//         arena->tail = (void *)((unsigned int *)arena->tail + size);
//         arena->commited_size = arena->commited_size + size;
//     }
//     return
// }
//free_block()
void reset_arena(struct Arena *arena){
    arena->reserved_size = 0;
    arena->commited_size = 0;
    arena->allocated_block = NULL;
    return;
}
void free_arena(struct Arena *arena){
    free(arena);
    return;
}
//#endif //ARENA_IMPLEMENTATION
