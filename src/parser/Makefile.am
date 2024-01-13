lib_LIBRARIES = libparser.a

libparser_a_SOURCES =  \
  parser.c \
  grammar_a-m.c \
  grammar_n-z.c \
  parser.h

libparser_a_CPPFLAGS = -I$(top_srcdir)/src

libparser_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

noinst_LIBRARIES = libparser.a
