lib_LIBRARIES = libexec.a

libexec_a_SOURCES =  \
  exec.c \
  builtins.c \
  exec_cmd.c \
  if.c \
  while.c \
  until.c \
  for.c \
  list.c \
  pipeline.c \
  negation.c \
  simple_command.c \
  and_or.c \
  exec.h

libexec_a_CPPFLAGS = -I$(top_srcdir)/src

libexec_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic -fsanitize=address -g

noinst_LIBRARIES = libexec.a
