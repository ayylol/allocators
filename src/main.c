#define BOG_ALLOC_IMPLEMENTATION
#include "bog_alloc.h"

int main(void){
  int i;
  Arena a = arena_alloc(1024);
  arena_push(&a, 10*sizeof(int));
  for (i=0; i<10; i++){
    ((int*)a.mem)[i]=i;
  }
  arena_pop(&a, 10);
  return 0;
}
