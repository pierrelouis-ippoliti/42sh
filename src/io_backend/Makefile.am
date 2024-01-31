lib_LIBRARIES = libiobackend.a

libiobackend_a_SOURCES =  \
  io_backend.c \
  io_backend.h

libiobackend_a_CPPFLAGS = -I$(top_srcdir)/src

libiobackend_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic -g -fsanitize=address

noinst_LIBRARIES = libiobackend.a
