lib_LIBRARIES = libvector.a

libvector_a_SOURCES =  \
  vector_init.c \
  vector_destroy.c \
  vector_remove.c \
  vector_resize.c \
  vector_reset.c \
  vector_print.c \
  vector_insert.c \
  vector_append.c \
  vector.h

libvector_a_CPPFLAGS = -I$(top_srcdir)/src

libvector_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic -g -fsanitize=address

noinst_LIBRARIES = libvector.a
