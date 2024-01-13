# define the sub directories
SUBDIRS = ast \
      parser \
      lexer \
      io_backend \
      pretty_printer \
      exec \
      builtins \
      err

bin_PROGRAMS = 42sh

42sh_SOURCES = 42sh.c

42sh_CPPFLAGS = -I%D%

42sh_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

42sh_LDADD =  \
       ast/libast.a \
       parser/libparser.a \
       lexer/liblexer.a \
       io_backend/libiobackend.a \
       pretty_printer/libprettyprinter.a \
       exec/libexec.a \
       builtins/libbuiltins.a \
       err/liberr.a
