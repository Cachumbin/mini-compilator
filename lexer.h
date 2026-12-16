#ifndef LEXER_H
#define LEXER_H

typedef enum {
    /*Palabras Reservadas */
    TOK_INT, 
    TOK_STRING,
    TOK_PRINT,
    TOK_IF,
    TOK_ELSE,
    TOK_WHILE,
    /*Tokens con Contenido*/
    TOK_IDENT,
    TOK_NUMERO,
    TOK_TEXTO,
    /*Tokens de un caracter*/
    TOK_ABRE_PAR,
    TOK_CIERRA_PAR,
    TOK_ABRE_LLAVE,
    TOK_CIERRA_LLAVE,
    TOK_PUNTOCOMA,
    TOK_IGUAL,
    TOK_MAS,
    TOK_MENOS,
    TOK_POR,
    TOK_DIV,
    TOK_MENOR,
    TOK_MAYOR,
    TOK_NO,
    /*Tokens de dos caracteres*/
    TOK_MENOR_IGUAL,
    TOK_MAYOR_IGUAL,
    TOK_IGUAL_IGUAL,
    TOK_DIFERENTE,
    /*Tokens especiales*/
    TOK_EOF,
    TOK_ERROR,
} TokenKind;

typedef struct {
    TokenKind kind;
    const char *start;
    int len;
    int line;
    int col;
} Token;

typedef struct {
    const char *src;
    const char *cur;
    int line;
    int col;
} Lexer;

void lexer_init( Lexer *lx, const char *src );
Token next_token( Lexer *lx );
const char *token_name( TokenKind k );

#endif