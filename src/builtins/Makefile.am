lib_LIBRARIES = libbuiltins.a

libbuiltins_a_SOURCES =  \
  echo.c \
  exit_builtin.c \
  cd.c \
  export.c \
  unset.c \
  utils.c \
  dot.c \
  builtins.h

libbuiltins_a_CPPFLAGS = -I$(top_srcdir)/src

libbuiltins_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic -fsanitize=address -g

noinst_LIBRARIES = libbuiltins.a
