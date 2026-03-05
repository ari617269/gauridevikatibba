#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define ARR_INIT_CAPACITY 1
typedef void (*push_fn)(void**,void*,size_t);
typedef void (*pop_fn)(void*,void*);
typedef size_t (*len_fn)(void*);
typedef void (*free_fn)(void*);
typedef struct{
 size_t count;
 size_t capacity;
 size_t elem_size;
 push_fn push;
 pop_fn pop;
 len_fn len;
 free_fn free;
}ArH;
ArH* get_header(void*);
void* get_data(ArH*);
ArH* arr_create(size_t elem_size);
void arr_push(void**, void*, size_t);
void arr_pop(void*,void*);
size_t arr_len(void*);
void arr_free(void* arr);
ArH* get_header(void *arr){
 return(ArH*)arr-1;
}
void* get_data(ArH *header){
 return (void*)(header+1);
}
ArH* arr_create(size_t elem_size){
 ArH *header = malloc(sizeof(ArH) + elem_size * ARR_INIT_CAPACITY);
 if (!header) return NULL;
 header->count = 0;
 header->capacity = ARR_INIT_CAPACITY;
 header->elem_size = elem_size;
 header->push=arr_push;
 header->pop=arr_pop;
 header->len=arr_len;
 header->free=arr_free;
 return header;
}
void arr_push(void **arr, void *x, size_t elem_size){
 if(*arr==NULL){
  ArH *header=arr_create(elem_size);
  if (header==NULL) return;
  *arr=(void*)(header+1);
 }
 ArH *header=get_header(*arr);
 if(header->count>=header->capacity){
  header->capacity*=2;
  header=realloc(header,header->elem_size*header->capacity+sizeof(ArH));
  *arr=(void*)(header+1);
 }
 void *dest = (char*)(*arr) + header->count * header->elem_size;
 memcpy(dest, x, header->elem_size);
 header->count++;
}
void arr_pop(void *arr,void *out){
 if(arr==NULL) return;
 ArH *header=get_header(arr);
 if(header->count==0) return;
 header->count--;
 void *src=(char*)arr+header->count*header->elem_size;
 if(out)
  memcpy(out,src,header->elem_size);
}
size_t arr_len(void* arr){
 return((ArH*)(arr)-1)->count;
}
void arr_free(void* arr){
 free((ArH*)arr-1);
}
int main(){
 ArH *array = arr_create(sizeof(int));
 int *numbers = get_data(array);
 int x=69;
 int* y=&x;
 array = get_header(numbers);
 array->push((void*)&numbers,y,sizeof(int));
 x=420;
 array = get_header(numbers);
 array->push((void*)&numbers,y,sizeof(int));
 x=1337;
 array = get_header(numbers);
 array->push((void*)&numbers,y,sizeof(int));
 x=1000001;
 array = get_header(numbers);
 array->pop(numbers,y);
 printf("%d ",*y);
 x=80085;
 array = get_header(numbers);
 array->push((void*)&numbers,y,sizeof(int));
 for(int i=0; i<array->len(numbers); i++){
  printf("%d ", numbers[i]);
 }
 array->free(numbers);
 numbers = NULL;
 array = NULL;
 y=NULL;
 return 0;
}
