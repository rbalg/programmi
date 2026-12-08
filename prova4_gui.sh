#!/bin/sh

DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$DIR" || exit 1

if [ ! -x ./prova4 ] || [ ./prova4.c -nt ./prova4 ]; then
	gcc -std=c11 -O2 ./prova4.c -o ./prova4 $(pkg-config --cflags --libs gtk4) || {
		echo "Compilazione del programma non riuscita." >&2
		exit 1
	}
fi

exec ./prova4
