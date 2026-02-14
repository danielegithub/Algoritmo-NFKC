#include "../include/nfkc.h"
#include <string.h>

typedef struct { const char *src; const char *dst; } Map;

/* Piccola tabella di mappatura (UTF-8 sorgente -> destinazione ASCII/espansa).
 * Ogni `src` è scritto come letterale UTF-8. Questa tabella è volutamente piccola
 * per mantenere l'esempio leggibile.
 */
static Map maps[] = {
    {"\xC2\xBD", "1/2"},     /* ½ */
    {"\xE2\x81\xB5", "5"},   /* ⁵ (superscript 5) */
    {"\xE2\x85\xA7", "VIII"},/* Ⅷ (roman eight) */
    {"\xC3\xA8", "e`"},      /* è -> represent as e + ` for clarity */
    {"\xE2\x84\x8C", "H"},   /* ℌ -> H (example symbol) */
    {NULL, NULL}
};

void normalize_nfkc(const char *in, char *out, size_t outsize) {
    size_t i = 0; /* indice in `in` */
    size_t j = 0; /* indice in `out` */

    if (!in || !out || outsize == 0) return;

    while (in[i] != '\0' && j + 1 < outsize) {
        int matched = 0;
        for (int m = 0; maps[m].src != NULL; ++m) {
            size_t sl = strlen(maps[m].src);
            if (sl == 0) continue;
            if (memcmp(in + i, maps[m].src, sl) == 0) {
                size_t dl = strlen(maps[m].dst);
                if (j + dl >= outsize) {
                    /* non c'è abbastanza spazio per copiare dst; tronca in sicurezza */
                    dl = outsize - 1 - j;
                }
                memcpy(out + j, maps[m].dst, dl);
                j += dl;
                i += sl;
                matched = 1;
                break;
            }
        }
        if (!matched) {
            /* copia un singolo byte (funziona per ASCII e lascia intatti gli altri byte UTF-8)
             * Per una vera implementazione Unicode bisognerebbe decodificare i codepoint.
             */
            out[j++] = in[i++];
        }
    }
    out[j] = '\0';
}
