lib_LIBRARIES = libparser.a

libparser_a_SOURCES =  \
  parser.c \
  element.c \
  compound_list.c \
  else_clause.c \
  command.c \
  and_or.c \
  input.c \
  list.c \
  simple_command.c \
  rule_if.c \
  rule_while.c \
  rule_until.c \
  rule_for.c \
  funcdec.c \
  shell_command.c \
  pipeline.c \
  redirection.c \
  prefix.c \
  parser.h

libparser_a_CPPFLAGS = -I$(top_srcdir)/src

libparser_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic -g -fsanitize=address

noinst_LIBRARIES = libparser.a
