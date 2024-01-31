lib_LIBRARIES = libexpand.a

libexpand_a_SOURCES =  \
  expand.c \
  expand_sq.c \
  expand_dq.c \
  expand_dollar.c \
  expand_dollar_acc.c \
  expand.h

libexpand_a_CPPFLAGS = -I$(top_srcdir)/src

libexpand_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic -g -fsanitize=address

noinst_LIBRARIES = libexpand.a
