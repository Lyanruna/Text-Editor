LIBS=-I./raylib/bin/raylib/include/ -L./raylib/bin/raylib/ -lraylib -lm -lX11
SOURCES=main.c editor.c buffer.c input.c

texte: main.c
	cc -o texte $(SOURCES) $(LIBS)
