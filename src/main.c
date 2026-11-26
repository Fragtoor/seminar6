#include "vector.h"

#include <stdio.h>

int main(void) {
  struct vector *v = vector_new(5);
  if (v == NULL) {
    return 1;
  }

  for (size_t i = 0; i <= 100; i++) {
    int64_t sq = (int64_t)i * (int64_t)i;
    if (!vector_push(v, sq)) {
      vector_free(v);
      return 1;
    }
  }

  vector_dump(v, stdout);
  vector_free(v);
  return 0;
}
