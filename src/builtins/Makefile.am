lib_LIBRARIES = libbuiltins.a

libbuiltins =  \
  echo.c \
  builtins.h

libbuiltins_a_CPPFLAGS = -I$(top_srcdir)/src

libbuiltins_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

noinst_LIBRARIES = libbuiltins.a
