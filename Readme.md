# writing my own malloc in C 

this project is just for me to build a dynamic memory allocator in C .

how this works is : 
we have an array that is the heap itself , this array is 64KB in size ( for the sake of the example ) 
and we have 2 other arrays that are heap_freed and heap_alloced , and each of them is made with a Heap_Chunk struct that is a start pointer and a size 
now I know that this is not the best implementation , and not even close maybe . but I built this with no ChatGPT and no yt tutorial so I'm proud of myself for doing it . 

