#ifndef BOG_ALLOC_H
#define BOG_ALLOC_H

#include <stddef.h>

typedef struct Arena {
  void *mem;
  size_t cap;
  size_t pos;
} Arena;

Arena arena_alloc(size_t size);
void arena_release(Arena* arena);

void *arena_push(Arena* arena, size_t size);
void *arena_push_zero(Arena* arena, size_t size);
void *arena_pop(Arena* arena, size_t size);

#define arena_push_array(arena, type, count) (type *)arena_push((arena), sizeof(type)*(count))
#define arena_push_array_zero(arena, type, count) (type *)arena_push_zero((arena), sizeof(type)*(count))
#define arena_push_struct(arena, type) arena_push_array((arena),(type), 1)
#define arena_push_struct_zero(arena, type) arena_push_array_zero((arena),(type), 1)

#endif /* BOG_ALLOC_H */

#ifdef BOG_ALLOC_IMPLEMENTATION
#include <sys/mman.h>
#include <string.h>
#include <assert.h>

Arena arena_alloc(size_t size){
  Arena arena = {};
  arena.mem = mmap (0, size, PROT_READ|PROT_WRITE, MAP_ANONYMOUS|MAP_PRIVATE, -1, 0);
  if (arena.mem == 0){ return arena; } /*  TODO: FATAL ERROR! */
  arena.cap = size;
  return arena;
}
void arena_release(Arena* arena){
  munmap(arena->mem, arena->cap);
  arena->cap = 0;
  arena->pos = 0;
}

void *arena_push(Arena* arena, size_t size){
  assert(arena->pos+size < arena->cap);
  arena->pos += size;
  return arena->mem + (arena->pos-size);
}
void *arena_push_zero(Arena* arena, size_t size){
  void *mem_loc = arena_push(arena, size);
  memset(mem_loc, 0, size);
  return mem_loc;
}
void *arena_pop(Arena* arena, size_t size){
  assert(arena->pos >= size);
  arena->pos -= size;
  return arena->mem + arena->pos;
}

#endif /* BOG_ALLOC_IMPLEMENTATION */
