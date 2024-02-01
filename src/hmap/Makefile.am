lib_LIBRARIES = libhmap.a

libhmap_a_SOURCES =  \
  hmap.c \
  hmap.h

libhmap_a_CPPFLAGS = -I$(top_srcdir)/src

libhmap_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic -g -fsanitize=address

noinst_LIBRARIES = libhmap.a
