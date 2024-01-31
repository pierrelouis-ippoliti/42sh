lib_LIBRARIES = liberr.a

liberr_a_SOURCES =  \
  err.c \
  err.h

liberr_a_CPPFLAGS = -I$(top_srcdir)/src

liberr_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic -g -fsanitize=address

noinst_LIBRARIES = liberr.a
