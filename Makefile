all:
	gcc -Isrc/include -Lsrc/lib -o chess chess.c -lSDL3 -lm -lSDL3_image
