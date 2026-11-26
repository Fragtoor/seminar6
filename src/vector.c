#include "vector.h"

#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#define INIT_GROW_CAP 5

struct vector {
  int64_t *items;
  size_t size;
  size_t cap;
};

static bool change_cap(struct vector *vec, size_t new_cap) {
  if (vec == NULL) {
    return false;
  }
  if (new_cap == 0) {
    free(vec->items);
    vec->items = NULL;
    vec->cap = 0;
    return true;
  }
  if (new_cap > SIZE_MAX / sizeof(int64_t)) {
    return false;
  }
  int64_t *tmp = realloc(vec->items, sizeof(int64_t) * new_cap);
  if (tmp == NULL) {
    return false;
  }
  vec->items = tmp;
  vec->cap = new_cap;
  return true;
}

static bool ensure_cap(struct vector *vec, size_t needed) {
  if (vec == NULL) {
    return false;
  }
  if (needed <= vec->cap) {
    return true;
  }
  size_t next = vec->cap == 0 ? INIT_GROW_CAP : vec->cap;
  while (next < needed) {
    if (next > SIZE_MAX / 2) {
      next = needed;
      break;
    }
    next *= 2;
  }
  return change_cap(vec, next);
}

struct vector *vector_new(size_t init_cap) {
  struct vector *vec = malloc(sizeof(struct vector));
  if (vec == NULL) {
    return NULL;
  }
  vec->items = NULL;
  vec->size = 0;
  vec->cap = 0;

  if (init_cap > 0 && !change_cap(vec, init_cap)) {
    free(vec);
    return NULL;
  }
  return vec;
}

void vector_free(struct vector *vec) {
  if (vec == NULL) {
    return;
  }
  free(vec->items);
  free(vec);
}

size_t vector_size(const struct vector *vec) {
  if (vec == NULL) {
    return 0;
  }
  return vec->size;
}

size_t vector_cap(const struct vector *vec) {
  if (vec == NULL) {
    return 0;
  }
  return vec->cap;
}

bool vector_at(const struct vector *vec, size_t idx, int64_t *res) {
  if (vec == NULL || res == NULL || idx >= vec->size) {
    return false;
  }
  *res = vec->items[idx];
  return true;
}

bool vector_set(struct vector *vec, size_t idx, int64_t val) {
  if (vec == NULL || idx >= vec->size) {
    return false;
  }
  vec->items[idx] = val;
  return true;
}

bool vector_push(struct vector *vec, int64_t val) {
  if (vec == NULL || vec->size == SIZE_MAX) {
    return false;
  }
  if (!ensure_cap(vec, vec->size + 1)) {
    return false;
  }
  vec->items[vec->size++] = val;
  return true;
}

bool vector_extend(struct vector *vec, const int64_t *arr, size_t len) {
  if (vec == NULL || (arr == NULL && len > 0)) {
    return false;
  }
  if (len == 0) {
    return true;
  }
  if (vec->size > SIZE_MAX - len) {
    return false;
  }
  if (!ensure_cap(vec, vec->size + len)) {
    return false;
  }
  memcpy(vec->items + vec->size, arr, sizeof(int64_t) * len);
  vec->size += len;
  return true;
}

bool vector_concat(struct vector *dst, const struct vector *src) {
  if (dst == NULL || src == NULL) {
    return false;
  }
  if (src->size == 0) {
    return true;
  }
  if (dst == src) {
    size_t len = dst->size;
    if (len > SIZE_MAX - len || !ensure_cap(dst, len * 2)) {
      return false;
    }
    memcpy(dst->items + len, dst->items, sizeof(int64_t) * len);
    dst->size += len;
    return true;
  }
  return vector_extend(dst, src->items, src->size);
}

bool vector_shrink(struct vector *vec) {
  if (vec == NULL) {
    return false;
  }
  if (vec->cap == vec->size) {
    return true;
  }
  return change_cap(vec, vec->size);
}

bool vector_resize(struct vector *vec, size_t new_size) {
  if (vec == NULL) {
    return false;
  }
  if (new_size > vec->size) {
    if (!ensure_cap(vec, new_size)) {
      return false;
    }
    for (size_t i = vec->size; i < new_size; i++) {
      vec->items[i] = 0;
    }
    vec->size = new_size;
    return true;
  }
  if (new_size < vec->size) {
    vec->size = new_size;
    return vector_shrink(vec);
  }
  return true;
}

static void print_elem(FILE *f, int64_t val) {
  fprintf(f, "%" PRId64 " ", val);
}

void vector_foreach(const struct vector *vec, void (*fn)(FILE *f, int64_t val),
                    FILE *f) {
  if (vec == NULL || fn == NULL || f == NULL) {
    return;
  }
  for (size_t i = 0; i < vec->size; i++) {
    fn(f, vec->items[i]);
  }
}

void vector_dump(const struct vector *vec, FILE *f) {
  if (vec == NULL || f == NULL) {
    return;
  }
  vector_foreach(vec, print_elem, f);
  fprintf(f, "\n");
}
