#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"

static char *leer_archivo(const char *ruta) {
    FILE *f = fopen(ruta, "rb");
    if (!f) return NULL;

    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *buf = malloc((size_t)n + 1);
    if (!buf) { fclose(f); return NULL; }

    size_t leidos = fread(buf, 1, (size_t)n, f);
    buf[leidos] = '\0';
    fclose(f);
    return buf;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "uso: %s archivo.mini\n", argv[0]);
        return 2;
    }

    char *src = leer_archivo(argv[1]);
    if (!src) {
        perror(argv[1]);
        return 1;
    }

    Lexer lx;
    lexer_init(&lx, src);

    for (;;) {
        Token t = next_token(&lx);
        if (t.kind == TOK_EOF) break;

        if (t.len == 0) {
            fprintf(stderr, "%d:%d: token vacío, el lexer no avanza\n", t.line, t.col);
            free(src);
            return 1;
        }

        printf("%d:%d\t%-18s '%.*s'\n", t.line, t.col, token_name(t.kind), t.len, t.start);

        if (t.kind == TOK_ERROR) {
            fprintf(stderr, "%d:%d: carácter o texto inválido '%.*s'\n", t.line, t.col, t.len, t.start);
            free(src);
            return 1;
        }
    }

    free(src);
    return 0;
}