#include <stdio.h>

#define BOG_ALLOC_IMPLEMENTATION
#include "bog_alloc.h"

int main(void){
  int i;
  Arena a = arena_alloc(1024);
  int* int_array = arena_push_array(&a, int, 10);
  for (i=0; i<10; i++){ int_array[i]=i; }
  for (i=0; i<10; i++){ printf("%d\n", int_array[i]); } printf("\n");

  arena_pop(&a, 10*sizeof(int));
  int_array = arena_push_array_zero(&a, int, 10);
  for (i=0; i<10; i++){ printf("%d\n", int_array[i]); } printf("\n");

  return 0;
}
