#include <ctype.h>

#include "utils/io_backend.h"
#include "utils/m_err.h"
#include "utils/m_string.h"
#include "utils/xmalloc.h"

enum token_kind
{
    INVALID,
    __TK_RESERVED_BEGIN,
    TK_FN,
    TK_ARROW,
    TK_INT,
    TK_RETURN,
    __TK_RESERVED_END,
    __TK_SYMBOLS_BEGIN,
    TK_OPAREN,
    TK_CPAREN,
    TK_OCURLY,
    TK_CCURLY,
    TK_SEMICOLON,
    __TK_SYMBOLS_END,
    TK_IDENTIFIER,
};

static char *token_strs[] = {
    [INVALID] = "INVALID",
    [TK_FN] = "TK_FN",
    [TK_ARROW] = "TK_ARROW",
    [TK_INT] = "TK_INT",
    [TK_RETURN] = "TK_RETURN",
    [TK_OPAREN] = "TK_OPAREN",
    [TK_CPAREN] = "TK_CPAREN",
    [TK_OCURLY] = "TK_OCURLY",
    [TK_CCURLY] = "TK_CCURLY",
    [TK_SEMICOLON] = "TK_SEMICOLON",
    [TK_IDENTIFIER] = "TK_IDENTIFIER",
};

static char *token_values[] = {
    [TK_FN] = "fn",         [TK_ARROW] = "->", [TK_INT] = "int",
    [TK_RETURN] = "return", [TK_OPAREN] = "(", [TK_CPAREN] = ")",
    [TK_OCURLY] = "{",      [TK_CCURLY] = "}", [TK_SEMICOLON] = ";",
};

struct token
{
    enum token_kind kind;
    char *content;
};

struct lexer
{
    struct io_backend *iob;
    struct token *current;
};

int is_delimiter(int c)
{
    return isblank(c);
}

struct lexer *init_lexer(struct io_backend *iob)
{
    struct lexer *res = xmalloc(sizeof(struct lexer));
    res->iob = iob;
    res->current = NULL;
    return res;
}

struct token *next(struct lexer *lexer)
{
    struct token *res = xmalloc(sizeof(struct token));

    for (;;)
    {
        int c = pop_char(lexer->iob);
        if (c == EOF)
            break;
    }
}

int main(int argc, char **argv)
{
    if (argc != 2)
        m_err(4, "argc mismatch");

    struct io_backend *iob = init_io_backend();
    io_setstring(iob, "fn main() { return 0; }");

    m_log("%s\n", argv[1]);

    return 0;
}
