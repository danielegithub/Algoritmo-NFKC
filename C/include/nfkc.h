#ifndef NFKC_H
#define NFKC_H

#include <stddef.h>

/* Normalize a UTF-8 input string using a tiny, pedagogical NFKC-style map.
 * - `in` must be a NUL-terminated UTF-8 string.
 * - `out` receives the normalized ASCII-ish output (always NUL-terminated).
 * - `outsize` is the size of the `out` buffer.
 *
 * This implementation is intentionally simple and not complete: it demonstrates
 * the idea of compatibility mappings and decomposition/composition for teaching.
 */
void normalize_nfkc(const char *in, char *out, size_t outsize);

#endif /* NFKC_H */
