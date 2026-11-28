#ifndef LLIST_H
#define LLIST_H

#include <stdbool.h>
#include <stddef.h>

typedef struct llist_element_t_ {
    struct llist_element_t_* previous;
    struct llist_element_t_* next;
    unsigned char payload[];
} llist_element_t;

typedef struct llist_t_ {
    size_t size;
    size_t item_size;
    size_t total_size;
    llist_element_t* head;
    llist_element_t* tail;
} llist_t;

typedef enum llist_status_t_ {
    LLIST_OK,
    LLIST_ERROR_ALLOCATION,
    LLIST_ERROR_BOUNDS,
    LLIST_ERROR_NULL,
    LLIST_ERROR_INVALID
} llist_status_t;

/// @brief initialize the given llist_t object
/// @param self the llist to initialize
/// @param element_size how large a single element is. use of sizeof(x) is recommended.
/// @return LLIST_OK if initialization succeeded, LLIST_ERROR_NULL if a null pointer was given, 
///     LLIST_ERROR_INVALID if element_size is zero
llist_status_t llist_init(llist_t* self, size_t element_size);

/// @brief releases resources used by this llist. Using the llist after this function is equivalent to using an
///     uninitialized llist
/// @param self the llist to destroy
/// @return LLIST_OK if destruction succeeded, VEC_ERROR_NULL if a null pointer was given
llist_status_t llist_destroy(llist_t* self);

//TODO: deep copy, add all

/// @brief return the number of elements in the llist
/// @param self the llist to check
/// @return the number of elements in the llist, or (size_t) -1 if a null pointer was given
size_t llist_size(const llist_t* self);

/// @brief check if the llist is empty
/// @param self the llist to check
/// @return true if the llist contains 0 elements, false if it contains at least 1 element or a null pointer was given
bool llist_is_empty(const llist_t* self);

/// @brief adds the element pointed to by source to the end of the given llist.
/// @param self the llist to add to
/// @param source a pointer to the element to add. Caller must guarantee element is valid until
///     the function call returns
/// @return LLIST_OK if adding the ellement succeeded, LLIST_ERROR_ALLOCATION if the creation of the new element failed
///     or LLIST_ERROR_NULL if llist or source was NULL
llist_status_t llist_push_back(llist_t* self, const void* source);

/// @brief removes the last element from the vec and writes it to the location
///     pointed to by destination. Shrinks the vec if it becomes empty enough
/// @param self the llist to pop from
/// @param destination a pointer to the location to write to. Caller must guarantee element is valid until
///     the function call returns. May be null, in which case the popped value is lost.
/// @return LLIST_ERROR_BOUNDS if there is no element to pop,
///     LLIST_ERROR_NULL if llist is NULL,
///     LLIST_OK otherwise
llist_status_t llist_pop_back(llist_t* self, void* destination);

/// @brief adds the element pointed to by source to the start of the given llist.
/// @param self the llist to add to
/// @param source a pointer to the element to add. Caller must guarantee element is valid until
///     the function call returns
/// @return LLIST_OK if adding the ellement succeeded, LLIST_ERROR_ALLOCATION if the creation of the new element failed
///     or LLIST_ERROR_NULL if llist or source was NULL
llist_status_t llist_push_front(llist_t* self, const void* source);

/// @brief removes the last element from the vec and writes it to the location
///     pointed to by destination. Shrinks the vec if it becomes empty enough
/// @param self the llist to pop from
/// @param destination a pointer to the location to write to. Caller must guarantee element is valid until
///     the function call returns. May be null, in which case the popped value is lost.
/// @return LLIST_ERROR_BOUNDS if there is no element to pop,
///     LLIST_ERROR_NULL if llist is NULL,
///     LLIST_OK otherwise
llist_status_t llist_pop_front(llist_t* self, void* destination);

/// @brief Reads the element at position index into destination
/// @param self the llist to read from
/// @param index the position to read from. The first element is 0
/// @param buffer where to write the value that has been read. Caller must
///     guarantee that buffer is valid until the function call returns
/// @return LLIST_OK if everything is fine, LLIST_ERROR_NULL if llist or destination is NULL
///     or LLIST_ERROR_BOUNDS if index >= llist_size(.)
llist_status_t llist_get(const llist_t* self, size_t index, void* destination);

/// @brief Set the element at position index to the value pointed to by source
/// @param self the llist to write to
/// @param index the position to write to. The first element is 0
/// @param buffer where the value to write is. Caller must
///     guarantee that buffer is valid until the function call returns
/// @return LLIST_OK if everything is fine, LLIST_ERROR_NULL if llist or source is NULL
///     or LLIST_ERROR_BOUNDS if index >= llist_size(llist)
llist_status_t llist_set(llist_t* self, size_t index, const void* source);

//TODO insert, pop at index, clear

/// @brief remove the element at the given index. If destinantion is not null, the value at the index is written to destination.
/// @param self the llist to pop from
/// @param index the index to pop. must be 0 <= x < size
/// @param destination a buffer to write the popped value to, or NULL
/// @return LLIST_OK if popping succeeded, LLIST_ERROR_NULL if self was null, LLIST_ERROR_BOUNDS
///     if the index was out of range
llist_status_t llist_pop(llist_t* self, size_t index, void* destination);

/// @brief insert the element pointed to by source at index.
/// @param self the llist to insert to
/// @param index the index to insert at. must be 0 <= x <= size
/// @param source a buffer to read the value to insert from
/// @return LLIST_OK if insertion succede, LLIST_ERROR_NULL if self or source was null, LLIST_ERROR_BOUNDS if index
///     was out of range, LIST_ERROR_ALLOCATION if no memory could be allocated for the new element
llist_status_t llist_insert(llist_t* self, size_t index, const void* source);

/// @brief reads the element at index 0 into destination, equivalent to llist_get(self, 0, destination)
/// @param self the llist to read from
/// @param destination where to write the value to. Caller must guarantee that the buffer is valid until the function
///     call returns
/// @return LLIST_OK if read succeeded, LLIST_ERROR_NULL if self or destination were null,
///     LLIST_ERROR_BOUNDS if list is empty
llist_status_t llist_get_head(const llist_t* self, void* destination);

/// @brief writes the value at source into the element at index 0, equivalent to llist_set(self, 0, source)
/// @param self the llist to write to
/// @param destination where to read the value from. Caller must guarantee that the buffer is valid until the function
///     call returns
/// @return LLIST_OK if write succeeded, LLIST_ERROR_NULL if self or destination were null,
///     LLIST_ERROR_BOUNDS if list is empty
llist_status_t llist_set_head(llist_t* self, const void* source);

/// @brief reads the last element of the llist into destination, equivalent to llist_get(self, [size - 1], destination)
/// @param self the llist to read from
/// @param destination where to write the value to. Caller must guarantee that the buffer is valid until the function
///     call returns
/// @return LLIST_OK if read succeeded, LLIST_ERROR_NULL if self or destination were null,
///     LLIST_ERROR_BOUNDS if list is empty
llist_status_t llist_get_tail(const llist_t* self, void* destination);

/// @brief writes the value at source into the last element of the llist, equivalent to llist_set(self, [size - 1], source)
/// @param self the llist to write to
/// @param destination where to read the value from. Caller must guarantee that the buffer is valid until the function
///     call returns
/// @return LLIST_OK if write succeeded, LLIST_ERROR_NULL if self or destination were null,
///     LLIST_ERROR_BOUNDS if list is empty
llist_status_t llist_set_tail(llist_t* self, const void* source);


#endif //LLIST_H
