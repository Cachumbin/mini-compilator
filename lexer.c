#include <string.h>
#include "lexer.h"

void lexer_init(Lexer *lx, const char *src) {
    lx->src  = src;
    lx->cur  = src;
    lx->line = 1;
    lx->col  = 1;
}

static char mirar(Lexer *lx) {
    return *lx->cur;
}

static char mirar2(Lexer *lx) {
    if (*lx->cur == '\0') {
        return '\0';
    }
    return lx->cur[1];
}

static char avanzar(Lexer *lx) {
    char c = *lx->cur;
    lx->cur++;
    if (c == '\n') {
        lx->line++;
        lx->col = 1;
    } else {
        lx->col++;
    }
    return c;
}

static void saltar_blancos(Lexer *lx) {
    for (;;) {
        char c = mirar(lx);
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            avanzar(lx);
        } else if (c == '/' && mirar2(lx) == '/') {
            while (mirar(lx) != '\0' && mirar(lx) != '\n') {
                avanzar(lx);
            }
        } else {
            return;
        }
    }
}

static int es_digito(char c) {
    return c >= '0' && c <= '9';
}

static int es_letra(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

static int es_palabra(const char *s, int len, const char *kw) {
    return (int)strlen(kw) == len && strncmp(s, kw, (size_t)len) == 0;
}

Token next_token(Lexer *lx) {
    saltar_blancos(lx);

    Token t;
    t.kind  = TOK_EOF;
    t.start = lx->cur;
    t.len   = 0;
    t.line  = lx->line;
    t.col   = lx->col;

    char c = mirar(lx);
    if (c == '\0') {
        return t;
    }

    avanzar(lx);
    switch (c) {
        case '(': t.kind = TOK_ABRE_PAR;     break;
        case ')': t.kind = TOK_CIERRA_PAR;   break;
        case '{': t.kind = TOK_ABRE_LLAVE;   break;
        case '}': t.kind = TOK_CIERRA_LLAVE; break;
        case ';': t.kind = TOK_PUNTOCOMA;    break;
        case '+': t.kind = TOK_MAS;          break;
        case '-': t.kind = TOK_MENOS;        break;
        case '*': t.kind = TOK_POR;          break;
        case '/': t.kind = TOK_DIV;          break;
        case '<':
            if (mirar(lx) == '=') {
                avanzar(lx);
                t.kind = TOK_MENOR_IGUAL;
            } else {
                t.kind = TOK_MENOR;
            }
            break;
        case '>':
            if (mirar(lx) == '=') {
                avanzar(lx);
                t.kind = TOK_MAYOR_IGUAL;
            } else {
                t.kind = TOK_MAYOR;
            }
            break;
        case '=':
            if (mirar(lx) == '=') {
                avanzar(lx);
                t.kind = TOK_IGUAL_IGUAL;
            } else {
                t.kind = TOK_IGUAL;
            }
            break;
        case '!':
            if (mirar(lx) == '=') {
                avanzar(lx);
                t.kind = TOK_DIFERENTE;
            } else {
                t.kind = TOK_NO;
            }
            break;
        case '"':
            for (;;) {
                char d = mirar(lx);
                if (d == '\0' || d == '\n') {
                    t.kind = TOK_ERROR;
                    break;
                }
                avanzar(lx);
                if (d == '"') {
                    t.kind = TOK_TEXTO;
                    break;
                }
                if (d == '\\') {
                    if (mirar(lx) == 'n') {
                        avanzar(lx);
                    } else {
                        t.kind = TOK_ERROR;
                        break;
                    }
                }
            }
            break;
        default:
            if (es_digito(c)) {
                while (es_digito(mirar(lx))) {
                    avanzar(lx);
                }
                t.kind = TOK_NUMERO;
                if (es_letra(mirar(lx))) {
                    while (es_letra(mirar(lx)) || es_digito(mirar(lx))) {
                        avanzar(lx);
                    }
                    t.kind = TOK_ERROR;
                }
            } else if (es_letra(c)) {
                while (es_letra(mirar(lx)) || es_digito(mirar(lx))) {
                    avanzar(lx);
                }
                int n = (int)(lx->cur - t.start);
                t.kind = TOK_IDENT;
                if (es_palabra(t.start, n, "int")) {
                    t.kind = TOK_INT;
                } else if (es_palabra(t.start, n, "string")) {
                    t.kind = TOK_STRING;
                } else if (es_palabra(t.start, n, "print")) {
                    t.kind = TOK_PRINT;
                } else if (es_palabra(t.start, n, "if")) {
                    t.kind = TOK_IF;
                } else if (es_palabra(t.start, n, "else")) {
                    t.kind = TOK_ELSE;
                } else if (es_palabra(t.start, n, "while")) {
                    t.kind = TOK_WHILE;
                }
            } else {
                t.kind = TOK_ERROR;
            }
            break;
    }
    t.len = (int)(lx->cur - t.start);
    return t;
}

const char *token_name(TokenKind k) {
    switch (k) {
        case TOK_INT:           return "TOK_INT";
        case TOK_STRING:        return "TOK_STRING";
        case TOK_PRINT:         return "TOK_PRINT";
        case TOK_IF:            return "TOK_IF";
        case TOK_ELSE:          return "TOK_ELSE";
        case TOK_WHILE:         return "TOK_WHILE";
        case TOK_IDENT:         return "TOK_IDENT";
        case TOK_NUMERO:        return "TOK_NUMERO";
        case TOK_TEXTO:         return "TOK_TEXTO";
        case TOK_ABRE_PAR:      return "TOK_ABRE_PAR";
        case TOK_CIERRA_PAR:    return "TOK_CIERRA_PAR";
        case TOK_ABRE_LLAVE:    return "TOK_ABRE_LLAVE";
        case TOK_CIERRA_LLAVE:  return "TOK_CIERRA_LLAVE";
        case TOK_PUNTOCOMA:     return "TOK_PUNTOCOMA";
        case TOK_IGUAL:         return "TOK_IGUAL";
        case TOK_MAS:           return "TOK_MAS";
        case TOK_MENOS:         return "TOK_MENOS";
        case TOK_POR:           return "TOK_POR";
        case TOK_DIV:           return "TOK_DIV";
        case TOK_MENOR:         return "TOK_MENOR";
        case TOK_MAYOR:         return "TOK_MAYOR";
        case TOK_NO:            return "TOK_NO";
        case TOK_MENOR_IGUAL:   return "TOK_MENOR_IGUAL";
        case TOK_MAYOR_IGUAL:   return "TOK_MAYOR_IGUAL";
        case TOK_IGUAL_IGUAL:   return "TOK_IGUAL_IGUAL";
        case TOK_DIFERENTE:     return "TOK_DIFERENTE";
        case TOK_EOF:           return "TOK_EOF";
        case TOK_ERROR:         return "TOK_ERROR";
    }
    return "?";
}


