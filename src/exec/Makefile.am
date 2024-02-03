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
  compound_list.c \
  and_or.c \
  fundec.c \
  exec.h

libexec_a_CPPFLAGS = -I$(top_srcdir)/src

libexec_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

noinst_LIBRARIES = libexec.a
