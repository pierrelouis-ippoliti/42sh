lib_LIBRARIES = liblexer.a

liblexer_a_SOURCES =  \
  lexer.h \
  lexer.c \
  update_current_token.c \
  pretty_print_token.c \
  lexer_pop.c \
  lexer_peek.c \
  handle_single_quotes.c \
  evaluate_token_type.c \
  clear_spaces.c \
  check_if_word.c \
  apply_word.c \
  apply_special_character.c \
  apply_redir.c 

liblexer_a_CPPFLAGS = -I$(top_srcdir)/src

liblexer_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

noinst_LIBRARIES = liblexer.a
