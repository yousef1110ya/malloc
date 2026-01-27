#include<assert.h>
#include<stdio.h>
#include<stdlib.h> 
#define false 0 
#define true  1 
#define bool _Bool

#define HEAP_CAP 640000 
#define HEAP_ALLOCED_CAP 1024 
#define HEAP_FREED_CAP HEAP_ALLOCED_CAP 

typedef struct {
	void *start;
	size_t size; 
}Heap_Chunk;

char heap[HEAP_CAP] = {0}; 
Heap_Chunk heap_alloced[HEAP_ALLOCED_CAP];
Heap_Chunk heap_freed[HEAP_FREED_CAP]; 
size_t heap_size = 0 ;
size_t heap_alloced_size = 0 ;
size_t heap_freed_size = 0 ; 


void *heap_alloc(size_t size){
	if(size > 0){
		assert(heap_size + size <= HEAP_CAP);	
	  	void *result = heap + heap_size; 
  		heap_size += size;
  
  
	  	const Heap_Chunk chunk = {
  			.start = result,
  			.size = size ,
  		};
  		assert(heap_alloced_size < HEAP_ALLOCED_CAP );
  		heap_alloced[heap_alloced_size++] = chunk; 
  		return result;
	} else {return NULL; } 
}

void heap_dump_alloced_chunks(void){
	printf("Allocated chunks (%zu): \n" , heap_alloced_size);
	for(size_t i = 0 ; i < heap_alloced_size ; i++ ){
		if(heap_alloced[i].start == NULL) continue ;
		printf("chunk %zu , start : %p , size : %zu \n " ,
				i , 
				heap_alloced[i].start, 
				heap_alloced[i].size);
	}
}

// DEV_NOTES : this would be a prototype not a production ready function and the complexity would be o(Alloced) 
void heap_free(void *ptr){
	// don't do any operations if the pointer is null . 
	if(ptr == NULL ) return;
	for(int i = 0 ; i < heap_alloced_size ; ++i){
		if(heap_alloced[i].start == ptr) {
			//TODO: 
			//1- add the chunk to the freed heap chunks 
			//2- remove the alloced chunk from the heap_alloced . 
			// DEV_QUESTION_FOR_SEARCH : that would make problems for us because the heap_alloced array will have empty places that will need to be re-allocated . but we don't have any idea how to do that and how to track thoschunks ( I think if we had a linked list for the heap_alloced that would save the problem , but that would require memory as poiter_size * HEAP_ALLOCED_CAP that would be alot more than the acceptable loss ) .
			const Heap_Chunk freed_chunk = {
				.start = ptr , 
				.size = heap_alloced[i].size ,
			}; 
			heap_freed[heap_freed_size++] = freed_chunk ; 
			printf("now I have a free chunk that is %p , and the size is : %zu \n", 
					freed_chunk.start , 
					freed_chunk.size );

			heap_alloced[i].start = NULL; 
			heap_alloced[i].size = 0; 
			//assert(false && "TODO: heap_free is not implemented " );

		}
	}
	(void) ptr;

}


void heap_collect(){

	assert(false && "TODO: heap_collect is not implemented " ); 

}


int main(){
	for(int i=1 ; i< 100 ; ++i){
		void *p = heap_alloc(i);	
		if(i %2 == 0 ) heap_free(p);
	}
	heap_dump_alloced_chunks();

	//heap_free(root);
	return 0;
}
