lib_LIBRARIES = liberr.a

liberr_a_SOURCES =  \
  err.c \
  err.h

liberr_a_CPPFLAGS = -I$(top_srcdir)/src

liberr_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic -fsanitize=address -g

noinst_LIBRARIES = liberr.a
