// What the compiler's lexer, `src/syntax/src/lex.rs`, reads by looking past a
// token: whether a name's `!` is its own, and where an interpolation ends.
//
// A name's trailing `!` makes it an effect's, unless it begins `!=`.
//
// An interpolation ends at its first `}`, and no `"`, `{` or comment stands
// before it. `INTERPOLATION_CONTENT` is an empty token returned after `${` only
// where that holds, so an interpolation the compiler refuses is an error here
// too.
//
// The scanner keeps no state.

#include "tree_sitter/parser.h"

enum TokenType {
  EFFECT_IDENTIFIER,
  INTERPOLATION_CONTENT
};

void *tree_sitter_faun_external_scanner_create(void) { return NULL; }

void tree_sitter_faun_external_scanner_destroy(void *payload) { (void)payload; }

unsigned tree_sitter_faun_external_scanner_serialize(void *payload, char *buffer) {
  (void)payload;
  (void)buffer;
  return 0;
}

void tree_sitter_faun_external_scanner_deserialize(void *payload, const char *buffer,
                                                   unsigned length) {
  (void)payload;
  (void)buffer;
  (void)length;
}

static bool is_space(int32_t c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

static bool is_word_char(int32_t c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
         c == '_';
}

static bool scan_effect_identifier(TSLexer *lexer) {
  if (!(lexer->lookahead >= 'a' && lexer->lookahead <= 'z') && lexer->lookahead != '_') {
    return false;
  }
  while (is_word_char(lexer->lookahead)) {
    lexer->advance(lexer, false);
  }
  if (lexer->lookahead != '!') {
    return false;
  }
  lexer->advance(lexer, false);
  if (lexer->lookahead == '=') {
    return false;
  }
  lexer->result_symbol = EFFECT_IDENTIFIER;
  return true;
}

// Looks to the interpolation's `}` and consumes nothing. A `#` is a
// character's only between two quotes.
static bool scan_interpolation_content(TSLexer *lexer) {
  lexer->mark_end(lexer);
  int32_t before = 0;
  while (!lexer->eof(lexer) && lexer->lookahead != '}') {
    int32_t c = lexer->lookahead;
    lexer->advance(lexer, false);
    if (c == '"' || c == '{' || (c == '#' && !(before == '\'' && lexer->lookahead == '\''))) {
      return false;
    }
    before = c;
  }
  if (lexer->eof(lexer)) {
    return false;
  }
  lexer->result_symbol = INTERPOLATION_CONTENT;
  return true;
}

bool tree_sitter_faun_external_scanner_scan(void *payload, TSLexer *lexer,
                                            const bool *valid_symbols) {
  (void)payload;
  // While the parser recovers from an error it accepts every token.
  if (valid_symbols[INTERPOLATION_CONTENT] && !valid_symbols[EFFECT_IDENTIFIER]) {
    return scan_interpolation_content(lexer);
  }
  if (!valid_symbols[EFFECT_IDENTIFIER]) {
    return false;
  }
  while (is_space(lexer->lookahead)) {
    lexer->advance(lexer, true);
  }
  return scan_effect_identifier(lexer);
}
