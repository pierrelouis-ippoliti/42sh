lib_LIBRARIES = liblexer.a

liblexer_a_SOURCES =  \
  lexer.h \
  lexer.c \
  lexer_pop.c \
  lexer_peek.c \
  token_recognition.c \
  categorize_token.c

liblexer_a_CPPFLAGS = -I$(top_srcdir)/src

liblexer_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic -g -fsanitize=address

noinst_LIBRARIES = liblexer.a
