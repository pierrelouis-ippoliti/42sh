lib_LIBRARIES = libvector.a

libast_a_SOURCES =  \
  vector_init.c \
  vector_destroy.c \
  vector_remove.c \
  vector_resize.c \
  vector_reset.c \
  vector_print.c \
  vector_insert.c \
  vector_append.c \
  vector.h

libast_a_CPPFLAGS = -I$(top_srcdir)/src

libast_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

noinst_LIBRARIES = libvector.a
