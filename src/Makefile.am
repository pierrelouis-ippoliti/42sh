# define the sub directories
SUBDIRS = ast \
      parser \
      lexer \
      io_backend \
      pretty_printer \
      hmap \
      exec \
      builtins \
      expand \
      err \
	  vector

bin_PROGRAMS = 42sh

42sh_SOURCES = main/42sh.c main/42sh.h main/shell.h

42sh_CPPFLAGS = -I%D%

42sh_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic -fsanitize=address

42sh_LDADD =  \
       ast/libast.a \
       parser/libparser.a \
       lexer/liblexer.a \
       io_backend/libiobackend.a \
       hmap/libhmap.a \
       pretty_printer/libprettyprinter.a \
       exec/libexec.a \
       builtins/libbuiltins.a \
       expand/libexpand.a \
       err/liberr.a \
	   vector/libvector.a
