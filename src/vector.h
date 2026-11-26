#ifndef _VECTOR_H_
#define _VECTOR_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

struct vector;

struct vector *vector_new(size_t init_cap);
void vector_free(struct vector *vec);

size_t vector_size(const struct vector *vec);
size_t vector_cap(const struct vector *vec);

bool vector_at(const struct vector *vec, size_t idx, int64_t *res);
bool vector_set(struct vector *vec, size_t idx, int64_t val);

bool vector_push(struct vector *vec, int64_t val);
bool vector_extend(struct vector *vec, const int64_t *arr, size_t len);
bool vector_concat(struct vector *dst, const struct vector *src);

bool vector_resize(struct vector *vec, size_t new_size);
bool vector_shrink(struct vector *vec);

void vector_foreach(const struct vector *vec, void (*fn)(FILE *f, int64_t val),
                    FILE *f);
void vector_dump(const struct vector *vec, FILE *f);

#endif
