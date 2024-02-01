lib_LIBRARIES = libprettyprinter.a

libprettyprinter_a_SOURCES =  \
  pretty_printer.c \
  pretty_printer.h

libprettyprinter_a_CPPFLAGS = -I$(top_srcdir)/src

libprettyprinter_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic -g -fsanitize=address

noinst_LIBRARIES = libprettyprinter.a
