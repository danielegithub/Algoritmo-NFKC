#include <stdio.h>
#include <stdlib.h>
#include "../include/nfkc.h"

int main(void) {
    const char *examples[] = {
        "caff\xC3\xA8",                 /* caffè */
        "Ho mangiato \xC2\xBD mela",    /* Ho mangiato ½ mela */
        "Potenza: 2\xE2\x81\xB5",      /* Potenza: 2⁵ */
        "Simbolo: Hello",                 /* semplice esempio senza simboli UTF-8 complessi */
        "Romano: \xE2\x85\xA7",        /* Ⅷ */
        NULL
    };

    char out[512];
    for (int i = 0; examples[i] != NULL; ++i) {
        normalize_nfkc(examples[i], out, sizeof(out));
        printf("Original : %s\n", examples[i]);
        printf("Normalized: %s\n\n", out);
    }

    return 0;
}
