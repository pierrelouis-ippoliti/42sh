SUBDIRS = src \
       tests

bin_PROGRAMS = 42sh

42sh_SOURCES = src/main/42sh.c src/main/42sh.h

42sh_CPPFLAGS = -I%D%

42sh_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

42sh_LDADD =  \
       src/ast/libast.a \
       src/parser/libparser.a \
       src/lexer/liblexer.a \
       src/io_backend/libiobackend.a \
       src/hmap/libhmap.a \
       src/pretty_printer/libprettyprinter.a \
       src/exec/libexec.a \
       src/builtins/libbuiltins.a \
       src/err/liberr.a
