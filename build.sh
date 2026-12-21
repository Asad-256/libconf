#!/bin/sh
set -xe

case "${1-}" in
    clean)
        rm conf.o libconf.a libconf.so example
        exit 0
        ;;
esac

CC="${CC:-cc}"
CFLAGS="${CFLAGS:=-O2}"

$CC $CFLAGS -c conf.c -o conf.o
ar rcs libconf.a conf.o

$CC $CFLAGS -fPIC -shared conf.c -o libconf.so

$CC $CFLAGS example.c libconf.a -o example
