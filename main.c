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
Heap_Chunk heap_freed[HEAP_FREED_CAP] ;
size_t heap_size = 0 ;
size_t heap_alloced_size = 0 ;
size_t heap_freed_size = 0 ; 

/*
// V1 : in this version the alloc function would only assign a new heap_alloced chunk to the  heap_alloced array , but because we have a heap_freed function that means we need to use the free chunks before doing this . 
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
*/

void *heap_alloc(size_t size){
	//TODO: 
	//1- this will go over all the free chunks in the code and when it findes a chunk that is bigger or equle to the chunk selected then will split it into 2 chunks and remove the first one from the freed and add the chunk to the alloced 
	// DEV_NOTES : in this function there would be an edge case , that only when we want to allocate a chunk that has the same size as the one we want to allocate => there will be a hole in the array and we want to fill it like in the heap_alloced arr . 
	// DEV_NOTES 2 : I have no idea how to fix it with optemal code so I'll just hard code it ^_^ . 
	for(size_t i = 0 ; i <= heap_freed_size ; ++i ){
		if(heap_freed[i].size > size){
			void *result = heap_freed[i].start; 
			const Heap_Chunk chunk = {
				.start = result,
				.size = size, 
			};
			heap_alloced[heap_alloced_size++] = chunk; 
			// to set the new pointer and size for the partition . 
			heap_freed[i].start += size ; 
			heap_freed[i].size -= size; 
			return result;
		}else if(heap_freed[i].size == size){
			// this is the edge case . 
			void *result = heap_freed[i].start;
			const Heap_Chunk chunk =  {
				.start = result , 
				.size = size , 
			};
			heap_alloced[heap_alloced_size++] = chunk; 
			for(int j = i ; j < heap_freed_size ; ++j ) {
				heap_freed[j] = heap_freed[j+1]; 
			}	
			heap_freed_size -= 1 ;
			return result; 
		}
	}
	printf("allocation failed , no memory found for this size \n");
	return NULL;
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
void heap_dump_freed_chunks(void){
	printf("free chunks (%zu): \n" , heap_freed_size);
	for(size_t i = 0 ; i < heap_freed_size ; i++ ){
		if(heap_freed[i].start == NULL) continue ;
		printf("chunk %zu , start : %p , size : %zu \n " ,
				i , 
				heap_freed[i].start, 
				heap_freed[i].size);
	}
}
void remove_holes_alloced_array(int index){
	// TODO: 
	// the main reason for this function is to remove the holes in the heap_alloced array after freeing the chunk . 
	for(int i = index ; i < heap_alloced_size ; ++i ) {
		heap_alloced[i] = heap_alloced[i+1]; 
	}	
	heap_alloced_size -= 1 ;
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
			// DEV_ASK : I have the idea to just take all the memory from the array and make heap_alloced[i] = heap_alloced[i+1] and going over all the array , but ofc this will make the lib painfully slow and that breaks my heart u know ?! 
			// but for now , I think I'll stick to this slow method . and when I'll find a better idea I'll replace this 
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
			// removing the alloced chunk ( I think I'll just make a function for now ) . 
			//assert(false && "TODO: heap_free is not implemented " );
			remove_holes_alloced_array(i);
			break;// to stop searching after finding the chunk we want to free . 
		}
	}

}


void heap_collect(){

	assert(false && "TODO: heap_collect is not implemented " ); 

}


int main(){
	heap_freed[0].start = heap ; 
	heap_freed[0].size = HEAP_CAP ;
	heap_freed_size = 1 ;
	heap_dump_freed_chunks();
	for(int i=100 ; i> 1 ; --i){
		void *p = heap_alloc(i);	
		if(i %2 != 0 ) heap_free(p);
	}
	heap_dump_alloced_chunks();
	heap_dump_freed_chunks();
	//heap_free(root);
	return 0;
}
