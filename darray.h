
//=========================================================================================================================
// /////////////////////////////////////////////// LICENCE ////////////////////////////////////////////////////////////////
//=========================================================================================================================

// MIT License

// Copyright (c) 2026 Gregory Irvine

// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:

// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.

// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

//==============================================================================================================================
// ///////////////////////////////////////////// README ////////////////////////////////////////////////////////////////////////
//==============================================================================================================================

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// INTRO:  	 | This h file contains 6 main macros, they generates a dynamic array and a set of functions to manage
// 		  	 | the dynamic array of that type.
//			 |
// USE:	 	 | DYNAMIC_ARRAY(type, typename, minimum_capacity, growth_rate) 
//			 | Type is the type of the elements of the array. Typename is the name of the array.
//			 | Minimum_capacity is the minimum number of elements that will be allocated for. 
//			 | A default minimum_capacity of 8 is provided under DARRAY_MC.
//			 | Growth_rate is the geometric growth rate multiplyer. A default growth rate of 2 under DARRAY_GR
//			 | eg DYNAMIC_ARRAY(char, string, DARRAY_MC, DARRAY_GR) 
//			 | produces a dynamic array of chars called string with the default minimum capacity and growth rate
//			 |	
// MULTILVL: | DYNAMIC_ARRAY_MULTILEVEL(type, typename, free_function, minimum_capacity, growth_rate) 
//			 | Is for custom data types that contain pointers to heap allocated data as to ensure no memory leaks.
//			 | If using DYNAMIC_ARRAY_MULTILEVEL a function of the form void function(type*) must be provided.
//			 | Any name can be used but it must take a pointer to the type contained in the array. 
//			 |
// DECL/IMPL:| DYNAMIC_ARRAY_DECL(type, typename)/DYNAIMC_ARRAY_IMPL(type, typename, minimum_capacity, growth_rate) 
//			 | both regular and MULTILEVEL. Are for portablility across large code bases by removing the requirement
//			 | for everything to be static inline. DECL is to be used in a header and IMPL is to be used in a source file.
//			 | They must both have the same typename and type for a given array otheriwse it won't work.
//		     |
// NOTE: 	 | Boolean returns are reserved for allocation failures thus there are no checks for out of bounds 
//			 | indexing and other invalid inputs
// 			 |
// GROWTH:   | growth rate supports floating point numbers however 
//			 | capacity is stored as an integer meaning partial capacities are not tracked. 
//			 | growth_rate * minimum_capacity must atleast be minimum_capacity + 1
//           |   
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-= 


//TODO REWRITE THIS LIST
//List of functions 


//_empty() returns an empty array object


//_init(typename* arr, size_t size, type* c_arr) 
// Initilizes the array if passed a NULL ptr in the c_arr argument it will call empty() must be used on an emtpy or unitilized array

//_homogeneous_init(typename* arr, size_t size, type item) 
// Initilizes the array to size where each element is item must be used on an emtpy or unititilized array

//_reinit(typename* arr, size_t size, type* c_arr) 
// Same as init but uses realloc instead of malloc. If an empty array is passed in will call init

//_homogeneus_reinit(typename* arr, size_t size, type item) 
// Same as homogeneus init but uses realloc instead of malloc. If an empty array is passed in will call homogeneus init

//_reserve_exact(typename *arr, type new_capacity) 
// Reserves exactly new capacity does nothing if new capacity < old capacity 
// accepts empty (data == NULL) but not uninitilized (data = undefined)

//_push(typename* arr, type value) 
// Pushes a item onto the end of the array with growth and null checks, 
// accepts empty (data == NULL) but not uninitilized (data = undefined)

//_push_unrestricted(typename* arr, type value) 
// Pushes an item onto the array but will not grow the capacity and doesn't check for empty array

//_pop(typename *arr) 
// Pops the last value off of the array

//_recalculate_capacity(typename *arr) 
// Reallocates capacity such that capacity = size or capcity = minimum_capacity whichever is larger

//_clear(typename *arr) 
// Resizes the array back to 0

//_reset(typename *arr) 
// Resets the array back to an empty array freeing data

//_free(typename *arr) 
// Just frees data does not reset capcity and size values

//_insert(typename *arr, size_t index, type item) 
// inserts item at index, cannot be used on an uninitilized array 

//TODO INSERT ARRAY AND C ARRAY

//_array_append(typename *arr1, typename *arr2) 
// appends arr2 and the end of arr1

//_c_array_appent(typename *arr, size_t size, type *c_arr) 
// appends c array of size size on the end of arr1

//_erase(typename *arr, size_t index) 
// removes the item at index

//_erase_range(typename *arr, size_t rangestart, size_t rangeend) 
// erases range beteen rangestart and rangeend

// MULTILEVEL
// multi level replaces clear, free, reset, reinit and homogeneus_reinit with ML versions that call free_function() on the data that is being lost

// erase and erase range are kept to be able to copy an element out of the array and delete the element in the array 
// but perserve heap allocated pointers

//_deep_erase(typename *arr, size_t index) 
// same as regular erase execpts calls free_function() for each element to ensure no memory leakage

//_deep_erase_range(*arr, rangestart, rangeend) 
// same as deep_erase but over a range


#ifndef ______DARRAY_H
#define ______DARRAY_H
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>


#define DARRAY_GR 2u 
#define DARRAY_MC 8u


#ifdef __GNUC__
#	define DARRAY_GCC_VER __GNUC__
#else
#	define DARRAY_GCC_VER 0 
#endif


#ifndef darray_has_builtin 
#	ifdef __has_builtin 
#		define darray_has_builtin(x) __has_builtin(x)
#	else 
#		define darray_has_builtin(x) 0
#	endif 
#endif

/** likely for compiler */
#ifndef darray_likely
#   if darray_has_builtin(__builtin_expect) || \
    (DARRAY_GCC_VER >= 4 && DARRAY_GCC_VER != 5)
#       define darray_likely(expr) __builtin_expect(!!(expr), 1)
#   else
#       define darray_likely(expr) (expr)
#   endif
#endif

/** unlikely for compiler */
#ifndef darray_unlikely
#   if darray_has_builtin(__builtin_expect) || \
    (DARRAY_GCC_VER >= 4 && DARRAY_GCC_VER != 5)
#       define darray_unlikely(expr) __builtin_expect(!!(expr), 0)
#   else
#       define darray_unlikely(expr) (expr)
#   endif
#endif


//==============================================================================================================================
// ////////////////////////////////////////// IMPLEMENTATION MACROS ////////////////////////////////////////////////////////////
//==============================================================================================================================


#define ___DECLARE_ARRAY(type, typename) typedef struct typename{ type *data; size_t size; size_t capacity;} typename; 
// declares the struct containing a data array pointer which will point to the raw data, a size value containing how many items
// are contained in the array, and a capacity value containing how many items can fit in allocated space 

//typename typename_empty() (little confusing it returns typename and the function would be called typename_empty)
#define ___EMPTY(type, typename)        \
	typename arr;                       \
	arr.data = NULL;                    \
	arr.size = 0;                       \
	arr.capacity = 0;                   \
	return arr;
// returns an empty array             

//bool typename_init(typename* arr, size_t size, type *c_arr)
#define ___INIT(type, typename, minimum_capacity, allocator_allocate)             \
	if (c_arr == NULL){                                                           \
		arr->data = NULL;                                                         \
		arr->capacity = 0;                                                        \
		arr->size = 0;                                                            \
	}else{                                                                        \
		arr->capacity = size > minimum_capacity ? size : minimum_capacity;        \
		arr->data = (type*)allocator_allocate##(arr->capacity * sizeof(type));                  \
		if(darray_likely(arr->data)){                                                            \
			memcpy(arr->data, c_arr, size * sizeof(type));                        \
			arr->size = size;                                                     \
		}else{                                                                    \
			arr->capacity = 0;                                                    \
			arr->size = 0;                                                        \
			return false;                                                         \
		}                                                                         \
	}                                                                             \
	return true;
//Initilizes the array with a c_array






//bool typename_homogenous_init(typename *arr, size_t size, type item)
#define ___HOMOGENOUS_INIT(type, typename, minimum_capacity, allocator_allocate)        \
	arr->capacity = size > minimum_capacity ? size : minimum_capacity;                  \
	arr->data = (type*)allocator_allocate##(arr->capacity * sizeof(type));              \
	if(darray_likely(arr->data)){                                                                      \
		arr->size = size;                                                               \
		for(size_t i = 0; i < size; ++i){                                               \
			arr->data[i] = item;                                                        \
		}                                                                               \
		return true;                                                                    \
	}else{                                                                              \
		arr->capacity = 0;                                                              \
		arr->size = 0;                                                                  \
		return false;                                                                   \
	}
//Initilizes the array with one repeating item

// bool typename_reinit(typename *arr, size_t size, type* c_arr)
#define ___REINIT(type, typename, minimum_capacity, allocator_allocate, allocator_reallocate)        \
	if(darray_unlikely(arr->data == NULL)){                                                                           \
		___INIT(type, typename, minimum_capacity, allocator_allocate)                                                    \
	}else{                                                                                           \
		size_t capacity = size > minimum_capacity ? size : minimum_capacity;                         \
		type* tmp = (type*)allocator_reallocate##(arr->data, capacity*sizeof(type));                                \
		if(darray_likely(tmp)){                                                                                     \
			arr->data = tmp;                                                                         \
			memcpy(arr->data, c_arr, size*sizeof(type));                                             \
			arr->size = size;                                                                        \
			arr->capacity = capacity;                                                                \
			return true;                                                                             \
		}else{                                                                                       \
			return false;                                                                            \
		}                                                                                            \
	}
//reinitilizes teh array with a c_arr

// bool typename_homogenous_reinit(typename *arr, size_t size, type item)
#define ___HOMOGENOUS_REINIT(type, typename, minimum_capacity, allocator_allocate, allocator_reallocate)                          \
	if(darray_unlikely(arr->data == NULL)){                                                              \
		___HOMOGENOUS_INIT(type,typename,minimum_capacity,allocator_allocate)                              \
	}else{                                                                              \
		size_t capacity = size > minimum_capacity ? size : minimum_capacity;        \
		type* tmp = (type*)allocator_reallocate##(arr->data, capacity*sizeof(type));                   \
		if(darray_likely(tmp)){                                                                        \
			arr->data = tmp;                                                            \
			arr->size = size;                                                           \
			arr->capacity = capacity;                                                   \
			for(size_t i = 0; i < size; ++i){                                           \
				arr->data[i] = item;                                                    \
			}                                                                           \
			return true;                                                                \
		}else{                                                                          \
			return false;                                                               \
		}                                                                               \
	}

//bool typename_reserve(typename* arr, size_t new_capacity)                                                              
#define ___RESERVE_EXACT(type, typename, minimum_capacity, allocator_allocate, allocator_reallocate)        \
	if(arr->data == NULL){                                                                                  \
		arr->size = 0;                                                                                      \
		new_capacity = new_capacity > minimum_capacity ? new_capacity : minimum_capacity;                   \
		arr->data = (type*)allocator_allocate##(new_capacity * sizeof(type));                               \
		if(darray_unlikely(arr->data == NULL)){                                                                              \
			arr->capacity = 0;                                                                              \
			return false;                                                                                   \
		}                                                                                                   \
	}                                                                                                       \
	else if(new_capacity > arr->capacity){                                                                  \
		type* tmp = allocator_reallocate##(arr->data, new_capacity * sizeof(type));                         \
		if(darray_unlikely(tmp == NULL)){                                                                                    \
			return false;                                                                                   \
		}                                                                                                   \
		arr->capacity = new_capacity;                                                                       \
		arr->data = tmp;                                                                                    \
	}                                                                                                       \
	return true;
//assuming allocation doesn't fail garantees capacity will be atleast new capacity 
//won't reduce the capacity if new_capacity < current capacity and capacity cannot be less than minimum capacity


// bool typename_push(typename *arr, type item)
#define ___PUSH(type, typename, minimum_capacity, growth_rate, allocator_allocate, allocator_reallocate)        \
	if(darray_unlikely(arr->size >= arr->capacity)){                                                                             \
		type* tmp;                                                                                              \
		size_t capacity;                                                                                        \
		if(darray_unlikely(arr->data == NULL)){                                                                                  \
			tmp = allocator_allocate##(minimum_capacity * sizeof(type));                                        \
			capacity = minimum_capacity;                                                                        \
			arr->size = 0;                                                                                      \
			if(darray_unlikely(tmp == NULL)){                                                                                    \
				arr->capacity = 0;                                                                              \
				return false;                                                                                   \
			}                                                                                                   \
		}else{                                                                                                  \
			capacity = (size_t)(growth_rate * arr->capacity);                                                   \
			tmp = allocator_reallocate##(arr->data, capacity * sizeof(type));                                   \
		}                                                                                                       \
		if(darray_unlikely(tmp == NULL)){                                                                                        \
			return false;                                                                                       \
		}                                                                                                       \
		arr->data = tmp;                                                                                        \
		arr->capacity = capacity;                                                                               \
	}                                                                                                           \
	arr->data[arr->size++] = item;                                                                              \
	return true;

// void push_unrestricted(typename *arr, type item)        
#define ___PUSH_UNRESTRICTED(type, typename)               \
	arr->data[arr->size++] = item;
// unrestricted push, to be used in hot paths along size reserve to side step the checks in regular push

// type typename_pop(typename *arr, type item)
#define ___POP(type, typename)                \
	return arr->data[--arr->size];
// pops the last item off the array 

// bool typename_recalculate_capacity(typename* arr)
#define ___RECALCULATE_CAPACITY(type, typename, minimum_capacity, allocator_reallocate)             \
	if(darray_likely(arr->size != arr->capacity && arr->capacity != minimum_capacity)){                            \
		if(darray_unlikely(arr->data == NULL)){                                                                      \
			return false;                                                                           \
		}                                                                                           \
		type* tmp;                                                                                  \
		size_t capacity;                                                                            \
		if(arr->size > minimum_capacity){                                                           \
			tmp = (type*)allocator_reallocate##(arr->data, arr->size * sizeof(type));               \
			capacity = arr->size;                                                                   \
		}else{                                                                                      \
			tmp = (type*)allocator_reallocate##(arr->data, minimum_capacity * sizeof(type));        \
			capacity = minimum_capacity;                                                            \
		}                                                                                           \
		if(darray_likely(tmp)){                                                                                    \
			arr->data = tmp;                                                                        \
			arr->capacity = capacity;                                                               \
			return true;                                                                            \
		}else{                                                                                      \
			return false;                                                                           \
		}                                                                                           \
	}                                                                                               \
	return true;
//returns array capacity to its current size or minimum_capacity whichever is larger


// void typename_clear(*typename arr)
#define ___CLEAR(type, typename)        \
	arr->size = 0;
// clears the array but retains its capacity

// void typename_reset(typename *type)
#define ___RESET(type, typename, allocator_free)        \
	arr->size = 0;                      \
	arr->capacity = 0;                  \
	allocator_free##(arr->data);                    \
	arr->data = NULL;
//fully resets the array frees data and sets size and capacity to 0

// void typename_free(typename* arr)
#define ___FREE(type, typename, allocator_free)		\
	allocator_free##(arr->data);
//only frees data to be used when the array is being discarded

// bool typename_insert(typename* arr, size_t index, type item)
#define ___INSERT(type, typename, growth_rate, allocator_reallocate)                      \
	if(darray_unlikely(arr->data == NULL)){                                                                \
		return false;                                                                     \
	}                                                                                     \
	if(darray_unlikely(arr->size == arr->capacity)){                                                       \
		size_t capacity = (size_t)(growth_rate * arr->capacity);                          \
		type* tmp = allocator_reallocate##(arr->data, capacity * sizeof(type));           \
		if(darray_unlikely(tmp == NULL)){                                                                  \
			return false;                                                                 \
		}                                                                                 \
		arr->data = tmp;                                                                  \
		arr->capacity = capacity;                                                         \
	}                                                                                     \
	memmove(arr->data+index+1, arr->data+index, (arr->size-index) * sizeof(type));        \
	arr->data[index] = item;                                                              \
	arr->size++;                                                                          \
	return true;
// inserts an intem into the array at the given index

// bool typename_insert_c_array(typename* arr, size_t index, size_t size, type* c_arr)                              
#define ___INSERT_C_ARRAY(type, typename, growth_rate, allocator_reallocate)                                                                              \
	if(arr->size + size > arr->capacity){                                                                                                                 \
		size_t capacity = (size_t)(growth_rate * arr->capacity) > (arr->size + size) ? (size_t)(growth_rate * arr->capacity)  :  arr->size + size;        \
		type* tmp = (type*)allocator_reallocate##(arr->data, capacity * sizeof(type));                                                                    \
		if(darray_unlikely(tmp == NULL)){                                                                                                                                  \
			return false;                                                                                                                                 \
		}                                                                                                                                                 \
		arr->data = tmp;                                                                                                                                  \
		arr->capacity = capacity;                                                                                                                         \
	}                                                                                                                                                     \
	memmove(arr->data+index+size, arr->data+index, (arr->size-index) * sizeof(type));                                                                     \
	memcpy(arr->data+index+size, c_arr, size * sizeof(type));                                                                                             \
	arr->size+=size;                                                                                                                                      \
	return true;
// inserts a standard c array of size size starting at index

// bool typename_insert_array(typename* arr, size_t index, typename* arr2)
#define ___INSERT_ARRAY(type, typename, growth_rate, allocator_reallocate)        \
	type* c_arr = arr2->data;                                                     \
	size_t size = arr2->size;                                                     \
	___INSERT_C_ARRAY(type, typename, growth_rate, allocator_reallocate)
// inserts arr2 into arr1 starting at index

// bool typename_c_array_appened(typename* arr, size_t size, type* c_arr)
#define ___C_ARRAY_APPEND(type, typename, growth_rate, allocator_reallocate)                                                                              \
	if(arr->size + size > arr->capacity){                                                                                                                 \
		size_t capacity = (size_t)(growth_rate * arr->capacity) > (arr->size + size) ? (size_t)(growth_rate * arr->capacity)  :  arr->size + size;        \
		type* tmp = (type*)allocator_reallocate##(arr->data, capacity * sizeof(type));                                                                    \
		if(darray_unlikely(tmp == NULL)){                                                                                                                                  \
			return false;                                                                                                                                 \
		}                                                                                                                                                 \
		arr->data = tmp;                                                                                                                                  \
		arr->capacity = capacity;                                                                                                                         \
	}                                                                                                                                                     \
	memcpy(arr->data + arr->size, c_arr, size * sizeof(type));                                                                                            \
	arr->size+=size;                                                                                                                                      \
	return true;

#define ___ARRAY_APPEND(type, typename, growth_rate, allocator_reallocate)        \
	type* c_arr = arr2->data;                                                     \
	size_t size = arr2->size;                                                     \
	___C_ARRAY_APPEND(type, typename, growth_rate, allocator_reallocate)

// void typename_erase(typename* arr, size_t index)
#define ___ERASE(type, typename)                                                                \
	memmove(arr->data+index, arr->data+index + 1, ((--arr->size)-index) * sizeof(type));

// erases the item at index if index is greater than the size of the array returns false 

#define ___ERASE_RANGE(type, typename)                                                                                \
	size_t reduction = rangeend - rangestart;                                                                         \
	memmove(arr->data + rangestart, arr->data + rangestart + rangeend, (arr->size - rangeend) * sizeof(type));        \
	arr->size -= reduction;

//erases a range of elements starting at range start and ending at range end returns false if rangeend < rangestart or rangeend > arr->size

#define ___MLREINIT(type, typename, free_function, minimum_capacity, allocator_allocate, allocator_reallocate)        \
	for(size_t i = 0; i < arr->size; ++i){                                                                            \
			free_function(&arr->data[i]);                                                                             \
	}                                                                                                                 \
	___REINIT(type, typename, minimum_capacity, allocator_allocate, allocator_reallocate)

#define ___MLHOMOGENOUS_REINIT(type, typename, free_function, minimum_capacity, allocator_allocate, allocator_reallocate)        \
	for(size_t i = 0; i < arr->size; ++i){                                             \
			free_function(&arr->data[i]);                                            \
	}                                                                                  \
	___HOMOGENOUS_REINIT(type, typename, minimum_capacity, allocator_allocate, allocator_reallocate)

#define ___MLFREE(type, typename, free_function, allocator_free)        \
	for(size_t i = 0; i < arr->size; ++i){              \
			free_function(&arr->data[i]);             \
	}                                                   \
	allocator_free##(arr->data);

#define ___MLCLEAR(type, typename, free_function)        \
	for(size_t i = 0; i < arr->size; ++i){               \
			free_function(&arr->data[i]);              \
	}                                                    \
	arr->size = 0;

#define ___MLRESET(type, typename, free_function, allocator_free)        \
	for(size_t i = 0; i < arr->size; ++i){               \
			free_function(&arr->data[i]);              \
	}                                                    \
	___RESET(type, typename, allocator_free)

#define ___DEEP_ERASE(type, typename, free_function)                                        \
	free_function(arr->data+index);                                                         \
	memmove(arr->data+index, arr->data+index + 1, (arr->size-index) * sizeof(type));        \
	arr->size--;


#define ___DEEP_ERASE_RANGE(type, typename, free_function)                                                                    \
	size_t reduction = rangeend - rangestart;                                                                                  \
	for(size_t i = rangestart; i < rangeend; i++){                                                                             \
		free_function(arr->data+i);                                                                                            \
	}                                                                                                                          \
	memmove(arr->data + rangestart, arr->data + rangestart + rangeend, (arr->size - rangeend) * sizeof(type));                 \
	arr->size -= reduction;


//==================================================================================================================================
// /////////////////////////////////////////////////////// STANDARD /////////////////////////////////////////////////////////
//==================================================================================================================================

#define DYNAMIC_ARRAY_CUSTOM_ALLOCATOR(type, typename, minimum_capacity, growth_rate, alocator_allocate, allocator_reallocate, allocator_free)                                                       \
	___DECLARE_ARRAY(type, typename)                                                                                                                                                                 \
	static inline typename typename##_empty(void){___EMPTY(type, typename)}                                                                                                                          \
	static inline bool typename##_init(typename *arr, size_t size, type* c_arr){___INIT( type, typename, minimum_capacity, allocator_allocate)}                                                      \
	static inline bool typename##_homogenous_init(typename *arr, size_t size,  type item){___HOMOGENOUS_INIT(type, typename, minimum_capacity, allocator_allocate)}                                  \
	static inline bool typename##_reinit(typename *arr, size_t size, type* c_arr){___REINIT(type, typename, minimum_capacity, allocator_allocate, allocator_reallocate)}                             \
	static inline bool typename##_homogenous_reinit(typename *arr, size_t size,  type item){___HOMOGENOUS_REINIT(type, typename, minimum_capacity, allocator_allocate, allocator_reallocate)}        \
	static inline bool typename##_push(typename *arr, type item){___PUSH(type, typename, minimum_capacity, growth_rate, allocator_allocate, allocator_reallocate)}                                   \
	static inline void typename##_push_unrestricted(typename *arr, type item){___PUSH_UNRESTRICTED(type, typename)}                                                                                  \
	static inline type typename##_pop(typename *arr){___POP(type,typename)}                                                                                                                          \
	static inline bool typename##_recalculate_capacity(typename *arr){___RECALCULATE_CAPACITY(type,typename, minimum_capacity, allocator_reallocate)}                                                \
	static inline void typename##_clear(typename *arr){___CLEAR(type,typename)}                                                                                                                      \
	static inline void typename##_reset(typename *arr){___RESET(type, typename, allocator_free)}                                                                                                     \
	static inline void typename##_free(typename *arr){___FREE(type, typename, allocator_free)}                                                                                                       \
	static inline bool typename##_reserve_exact(typename *arr, size_t new_capacity){___RESERVE_EXACT(type, typename, minimum_capacity, allocator_allocate, allocator_reallocate)}                    \
	static inline bool typename##_insert(typename *arr, size_t index, type item){___INSERT(type, typename, growth_rate, allocator_reallocate)}                                                       \
	static inline bool typename##_insert_c_array(typename* arr, size_t index, size_t size, type* c_arr){___INSERT_C_ARRAY(type, typename, growth_rate, allocator_reallocate)}                        \
	static inline bool typename##_insert_array(typename* arr, size_t index, typename* arr2){___INSERT_ARRAY(type, typename, growth_rate, allocator_reallocate)}                                      \
	static inline bool typename##_c_array_append(typename* arr, size_t size, type* c_arr){___C_ARRAY_APPEND(type, typename, growth_rate, allocator_reallocate)}                                      \
	static inline bool typename##_array_append(typename* arr, typename* arr2){___ARRAY_APPEND(type, typename, growth_rate, allocator_reallocate)}                                                    \
	static inline void typename##_erase(typename *arr, size_t index){___ERASE(type,typename)}                                                                                                        \
	static inline void typename##_erase_range(typename *arr, size_t rangestart, size_t rangeend){___ERASE_RANGE(type, typename)}

#define DYNAMIC_ARRAY(type, typename, minimum_capacity, growth_rate) DYNAMIC_ARRAY_CUSTOM_ALLOCATOR(type, typename, minimum_capacity, growth_rate, malloc, realloc, free)
//==================================================================================================================================
// //////////////////////////////////////////////////// STANDARD DECL/IMPL ////////////////////////////////////////////////////////////
//==================================================================================================================================
	
#define DYNAMIC_ARRAY_CUSTOM_ALLOCATOR_DECL(type, typename, allocator_free)                                                \
	___DECLARE_ARRAY(type, typename)                                                                                       \
	/* HEADER DEFINED INLINE FUNCTIONS */                                                                                  \
	static inline void typename##_clear(typename *arr){___CLEAR(type,typename)}                                            \
	static inline void typename##_reset(typename *arr){___RESET(type, typename, allocator_free)}                           \
	static inline void typename##_free(typename *arr){___FREE(type, typename, allocator_free)}                             \
	static inline typename typename##_empty(void){___EMPTY(type, typename)}                                                \
	static inline void typename##_push_unrestricted(typename *arr, type item){___PUSH_UNRESTRICTED(type, typename)}        \
	static inline type typename##_pop(typename *arr){___POP(type,typename)}                                                \
	/* SIGNATURES */                                                                                                       \
	bool typename##_init(typename *arr, size_t size, type* c_arr);                                                         \
	bool typename##_homogenous_init(typename *arr, size_t size,  type item);                                               \
	bool typename##_reinit(typename *arr, size_t size, type* c_arr);                                                       \
	bool typename##_homogenous_reinit(typename *arr, size_t size,  type item);                                             \
	bool typename##_push(typename *arr, type item);                                                                        \
	bool typename##_recalculate_capacity(typename *arr);                                                                   \
	bool typename##_reserve_exact(typename *arr, size_t new_capacity);                                                     \
	bool typename##_insert(typename *arr, size_t index, type item);                                                        \
	bool typename##_insert_c_array(typename* arr, size_t index, size_t size, type* c_arr);                                 \
	bool typename##_insert_array(typename* arr, size_t index, typename* arr2);                                             \
	bool typename##_c_array_append(typename* arr, size_t size, type* c_arr);                                               \
	bool typename##_array_append(typename* arr, typename* arr2);                                                           \
	void typename##_erase(typename *arr, size_t index);                                                                    \
	void typename##_erase_range(typename *arr, size_t rangestart, size_t rangeend);

#define DYNAMIC_ARRAY_DECL(type, typename) DYNAMIC_ARRAY_CUSTOM_ALLOCATOR_DECL(type, typename, free)

#define DYNAMIC_ARRAY_CUSTOM_ALLOCATOR_IMPL(type, typename, minimum_capacity, growth_rate, allocator_allocate, allocator_reallocate)                                                   \
	bool typename##_init(typename *arr, size_t size, type* c_arr){___INIT(type, typename, minimum_capacity, allocator_allocate)}                                                       \
	bool typename##_homogenous_init(typename *arr, size_t size,  type item){___HOMOGENOUS_INIT(type, typename, minimum_capacity, allocator_allocate)}                                  \
	bool typename##_reinit(typename *arr, size_t size, type* c_arr){___REINIT(type, typename, minimum_capacity, allocator_allocate, allocator_reallocate)}                             \
	bool typename##_homogenous_reinit(typename *arr, size_t size,  type item){___HOMOGENOUS_REINIT(type, typename, minimum_capacity, allocator_allocate, allocator_reallocate)}        \
	bool typename##_push(typename *arr, type item){___PUSH(type, typename, minimum_capacity, growth_rate, allocator_allocate, allocator_reallocate)}                                   \
	bool typename##_recalculate_capacity(typename *arr){___RECALCULATE_CAPACITY(type,typename, minimum_capacity, allocator_reallocate)}                                                \
	bool typename##_reserve_exact(typename *arr, size_t new_capacity){___RESERVE_EXACT(type, typename, minimum_capacity, allocator_allocate, allocator_reallocate)}                    \
	bool typename##_insert(typename *arr, size_t index, type item){___INSERT(type, typename, growth_rate, allocator_reallocate)}                                                       \
	bool typename##_insert_c_array(typename* arr, size_t index, size_t size, type* c_arr){___INSERT_C_ARRAY(type, typename, growth_rate, allocator_reallocate)}                        \
	bool typename##_insert_array(typename* arr, size_t index, typename* arr2){___INSERT_ARRAY(type, typename, growth_rate, allocator_reallocate)}                                      \
	bool typename##_c_array_append(typename* arr, size_t size, type* c_arr){___C_ARRAY_APPEND(type, typename, growth_rate, allocator_reallocate)}                                      \
	bool typename##_array_append(typename* arr, typename* arr2){___ARRAY_APPEND(type, typename, growth_rate, allocator_reallocate)}                                                    \
	void typename##_erase(typename *arr, size_t index){___ERASE(type,typename)}                                                                                                        \
	void typename##_erase_range(typename *arr, size_t rangestart, size_t rangeend){___ERASE_RANGE(type, typename)}

#define DYNAMIC_ARRAY_IMPL(type, typename, minimum_capacity, growth_rate) DYNAMIC_ARRAY_CUSTOM_ALLOCATOR_IMPL(type, typename, minimum_capacity, growth_rate, malloc, realloc, free)

//==================================================================================================================================
////////////////////////////////////////////////////////  MULTILEVEL //////////////////////////////////////////////////////////////
//==================================================================================================================================

#define DYNAMIC_ARRAY_MULTILEVEL_CUSTOM_ALLOCATOR(type, typename, free_function, minimum_capacity, growth_rate, allocator_allocate, allocator_reallocate, allocator_free)                                             \
	___DECLARE_ARRAY(type, typename)                                                                                                                                                                                  \
	static inline typename typename##_empty(void){___EMPTY(type, typename)}                                                                                                                                           \
	static inline bool typename##_init(typename *arr, size_t size, type* c_arr){___INIT( type, typename, minimum_capacity, allocator_allocate )}                                                                      \
	static inline bool typename##_homogenous_init(typename *arr, size_t size,  type item){___HOMOGENOUS_INIT(type, typename, minimum_capacity, allocator_allocate)}                                                   \
	static inline bool typename##_reinit(typename *arr, size_t size, type* c_arr){___MLREINIT(type, typename, free_function, minimum_capacity, allocator_allocate, allocator_reallocate)}                             \
	static inline bool typename##_homogenous_reinit(typename *arr, size_t size,  type item){___MLHOMOGENOUS_REINIT(type, typename, free_function, minimum_capacity, allocator_allocate, allocator_reallocate)}        \
	static inline bool typename##_push(typename *arr, type item){___PUSH(type, typename, minimum_capacity, growth_rate, allocator_allocate, allocator_reallocate)}                                                    \
	static inline void typename##_push_unrestricted(typename *arr, type item){___PUSH_UNRESTRICTED(type, typename)}                                                                                                   \
	static inline type typename##_pop(typename *arr){___POP(type,typename)}                                                                                                                                           \
	static inline bool typename##_recalculate_capacity(typename *arr){___RECALCULATE_CAPACITY(type,typename, minimum_capacity, allocator_reallocate)}                                                                 \
	static inline void typename##_clear(typename *arr){___MLCLEAR(type,typename, free_function)}                                                                                                                      \
	static inline void typename##_reset(typename *arr){___MLRESET(type, typename, free_function, free)}                                                                                                               \
	static inline void typename##_free(typename *arr){___MLFREE(type, typename, free_function, free)}                                                                                                                 \
	static inline bool typename##_reserve_exact(typename *arr, size_t new_capacity){___RESERVE_EXACT(type, typename, minimum_capacity, allocator_allocate, allocator_reallocate)}                                     \
	static inline bool typename##_insert(typename *arr, size_t index, type item){___INSERT(type, typename, minimum_capacity, allocator_reallocate)}                                                                   \
	static inline bool typename##_insert_c_array(typename* arr, size_t index, size_t size, type* c_arr){___INSERT_C_ARRAY(type, typename, growth_rate, allocator_reallocate)}                                         \
	static inline bool typename##_insert_array(typename* arr, size_t index, typename* arr2){___INSERT_ARRAY(type, typename, growth_rate, allocator_reallocate)}                                                       \
	static inline bool typename##_c_array_append(typename* arr, size_t size, type* c_arr){___C_ARRAY_APPEND(type, typename, growth_rate, allocator_reallocate)}                                                       \
	static inline bool typename##_array_append(typename* arr, typename* arr2){___ARRAY_APPEND(type, typename, growth_rate, allocator_reallocate)}                                                                     \
	static inline void typename##_erase(typename *arr, size_t index){___ERASE(type,typename)}                                                                                                                         \
	static inline void typename##_deep_erase(typename *arr, size_t index){___DEEP_ERASE(type,typename, free_function)}                                                                                                \
	static inline void typename##_erase_range(typename *arr, size_t rangestart, size_t rangeend){___ERASE_RANGE(type, typename)}                                                                                      \
	static inline void typename##_deep_erase_range(typename *arr, size_t rangestart, size_t rangeend){___DEEP_ERASE_RANGE(type, typename, free_function)}

#define DYNAMIC_ARRAY_MULTILEVEL(type, typename, free_function, minimum_capacity, growth_rate) DYNAMIC_ARRAY_MULTILEVEL_CUSTOM_ALLOCATOR(type, typename, free_function, minimum_capacity, growth_rate, malloc, realloc, free)

//==================================================================================================================================
// //////////////////////////////////////////////////// MULTILEVEL DECL/IMPL ////////////////////////////////////////////////
//==================================================================================================================================

#define DYNAMIC_ARRAY_MULTILEVEL_CUSTOM_ALLOCATOR_DECL(type, typename, free_function)                                      \
	___DECLARE_ARRAY(type, typename)                                                                                       \
	/* HEADER DEFINED INLINE FUNCTIONS */                                                                                  \
	static inline typename typename##_empty(void){___EMPTY(type, typename)}                                                \
	static inline void typename##_push_unrestricted(typename *arr, type item){___PUSH_UNRESTRICTED(type, typename)}        \
	static inline type typename##_pop(typename *arr){___POP(type,typename)}                                                \
	/* SIGNATURES */                                                                                                       \
	void typename##_clear(typename *arr);                                                                                  \
	void typename##_reset(typename *arr);                                                                                  \
	void typename##_free(typename *arr);                                                                                   \
	bool typename##_init(typename *arr, size_t size, type* c_arr);                                                         \
	bool typename##_homogenous_init(typename *arr, size_t size,  type item);                                               \
	bool typename##_reinit(typename *arr, size_t size, type* c_arr);                                                       \
	bool typename##_homogenous_reinit(typename *arr, size_t size,  type item);                                             \
	bool typename##_push(typename *arr, type item);                                                                        \
	bool typename##_recalculate_capacity(typename *arr);                                                                   \
	bool typename##_reserve_exact(typename *arr, size_t new_capacity);                                                     \
	bool typename##_insert(typename *arr, size_t index, type item);                                                        \
	bool typename##_insert_c_array(typename* arr, size_t index, size_t size, type* c_arr);                                 \
	bool typename##_insert_array(typename* arr, size_t index, typename* arr2);                                             \
	bool typename##_c_array_append(typename* arr, size_t size, type* c_arr);                                               \
	bool typename##_array_append(typename* arr, typename* arr2);                                                           \
	void typename##_erase(typename *arr, size_t index);                                                                    \
	void typename##_deep_erase(typename *arr, size_t index);                                                               \
	void typename##_erase_range(typename *arr, size_t rangestart, size_t rangeend);                                        \
	void typename##_deep_erase_range(typename *arr, size_t rangestart, size_t rangeend);

#define DYNAMIC_ARRAY_MULTILEVEL_DECL(type, typename, free_function) DYNAMIC_ARRAY_MULTILEVEL_CUSTOM_ALLOCATOR_DECL(type, typename, free_function)

#define DYNAMIC_ARRAY_MULTILEVEL_CUSTOM_ALLOCATOR_IMPL(type, typename, free_function, minimum_capacity, growth_rate, allocator_allocate, allocator_reallocate, allocator_free)                                                           \
	bool typename##_init(typename *arr, size_t size, type* c_arr){___INIT(type, typename, minimum_capacity, allocator_allocate)}                                                                        \
	bool typename##_homogenous_init(typename *arr, size_t size,  type item){___HOMOGENOUS_INIT(type, typename, minimum_capacity, allocator_allocate)}                                                   \
	bool typename##_reinit(typename *arr, size_t size, type* c_arr){___MLREINIT(type, typename, free_function, minimum_capacity, allocator_allocate, allocator_reallocate)}                             \
	bool typename##_homogenous_reinit(typename *arr, size_t size,  type item){___MLHOMOGENOUS_REINIT(type, typename, free_function, minimum_capacity, allocator_allocate, allocator_reallocate)}        \
	bool typename##_push(typename *arr, type item){___PUSH(type, typename, minimum_capacity, growth_rate, allocator_allocate, allocator_reallocate)}                                                    \
	bool typename##_recalculate_capacity(typename *arr){___RECALCULATE_CAPACITY(type,typename, minimum_capacity, allocator_reallocate)}                                                                 \
    void typename##_clear(typename *arr){___MLCLEAR(type,typename, free_function)}                                                                                                                      \
    void typename##_reset(typename *arr){___MLRESET(type, typename, free_function, free)}                                                                                                               \
    void typename##_free(typename *arr){___MLFREE(type, typename, free_function, free)}                                                                                                                 \
	bool typename##_reserve_exact(typename *arr, size_t new_capacity){___RESERVE_EXACT(type, typename, minimum_capacity, allocator_allocate, allocator_reallocate)}                                     \
	bool typename##_insert(typename *arr, size_t index, type item){___INSERT(type, typename, growth_rate, allocator_reallocate)}                                                                        \
	bool typename##_insert_c_array(typename* arr, size_t index, size_t size, type* c_arr){___INSERT_C_ARRAY(type, typename, growth_rate, allocator_reallocate)}                                         \
	bool typename##_insert_array(typename* arr, size_t index, typename* arr2){___INSERT_ARRAY(type, typename, growth_rate, allocator_reallocate)}                                                       \
	bool typename##_c_array_append(typename* arr, size_t size, type* c_arr){___C_ARRAY_APPEND(type, typename, growth_rate, allocator_reallocate)}                                                       \
	bool typename##_array_append(typename* arr, typename* arr2){___ARRAY_APPEND(type, typename, growth_rate, allocator_reallocate)}                                                                     \
    void typename##_erase(typename *arr, size_t index){___ERASE(type,typename)}                                                                                                                         \
    void typename##_deep_erase(typename *arr, size_t index){___DEEP_ERASE(type,typename, free_function)}                                                                                                \
    void typename##_erase_range(typename *arr, size_t rangestart, size_t rangeend){___ERASE_RANGE(type, typename)}                                                                                      \
    void typename##_deep_erase_range(typename *arr, size_t rangestart, size_t rangeend){___DEEP_ERASE_RANGE(type, typename, free_function)}

#define DYNAMIC_ARRAY_MULTILEVEL_IMPL(type, typename, free_function, minimum_capacity, growth_rate) DYNAMIC_ARRAY_MULTILEVEL_CUSTOM_ALLOCATOR_IMPL(type, typename, free_funcion, minimum_capacity, growth_rate, malloc, realloc, free)

#endif