#ifndef ARRAY_H
#define ARRAY_H

#include <stddef.h>

struct array
{
    size_t cap;
    size_t len;
    void **data;
};

/**
** \brief Allocates and initializes a new array with the specified base
** capacity.
** \param basecap Initial capacity for the array
** \return Pointer to newly allocated array structure
*/
struct array *array_new(size_t basecap);

/**
** \brief Deallocates the array structure, not the data.
** \param arr Array to free
*/
void array_free(struct array *arr);

/**
** \brief Changes the array capacity to the specified size.
** \param arr Array to resize
** \param size New size
** \return 0 on success, -1 on failure
*/
int array_resize(struct array *arr, size_t size);

/**
** \brief Appends a pointer to the end of the array, growing if necessary.
** \param arr Array to push to
** \param ptr Pointer to push
** \return 0 on success, -1 on failure
*/
int array_push(struct array *arr, void *ptr);

/**
** \brief Inserts a pointer at the beginning of the array.
** \param arr Array to push to
** \param ptr Pointer to push
** \return 0 on success, -1 on failure
*/
int array_push_front(struct array *arr, void *ptr);

/**
** \brief Removes and returns the last element from the array.
** \param arr Array to pop from
** \return Pointer to the popped element, or NULL if array is empty
*/
void *array_pop(struct array *arr);

/**
** \brief Removes and returns the first element from the array.
** \param arr Array to pop from
** \return Pointer to the popped element, or NULL if array is empty
*/
void *array_pop_front(struct array *arr);

/**
** \brief Returns the last element without removing it.
** \param arr Array to peek at
** \return Pointer to the last element, or NULL if array is empty
*/
void *array_peak(struct array *arr);

/**
** \brief Copies all elements from src array to the end of dst array.
** \param dst Destination array
** \param src Source array
*/
void array_append_all(struct array *dst, struct array *src);

#endif /* ! ARRAY_H */
