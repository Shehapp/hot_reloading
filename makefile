

all: libplugin.so main

CFLAGS = \
	-g\
	-Wextra\
	-Wall\
	-D_GNU_SOURCE\

main: main.c
	gcc $(CFLAGS) main.c -o main -ldl -Wl,-rpath=./ -Wl,--export-dynamic

libplugin.so: plugin.c hot_api.h
	gcc $(CFLAGS) -shared -fPIC plugin.c -o libplugin.so

clean:
	rm -f libplugin.so main