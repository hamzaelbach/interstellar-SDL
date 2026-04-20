# Makefile – Jeu SDL2 Level 1 & 2
# Structure conforme au guide des profs

jeu: main.o joueur.o ennemi.o ennemilev1.o background.o minimap.o puzzle.o PuzzleSDL/source.o
	gcc main.o joueur.o ennemi.o ennemilev1.o background.o minimap.o puzzle.o PuzzleSDL/source.o -o jeu -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf -lm

main.o: main.c header.h
	gcc -c main.c

joueur.o: joueur.c header.h
	gcc -c joueur.c

ennemi.o: ennemi.c header.h
	gcc -c ennemi.c

ennemilev1.o: ennemilev1.c header.h
	gcc -c ennemilev1.c

background.o: background.c header.h
	gcc -c background.c

minimap.o: minimap.c header.h
	gcc -c minimap.c

puzzle.o: puzzle.c header.h
	gcc -c puzzle.c

PuzzleSDL/source.o: PuzzleSDL/source.c PuzzleSDL/header.h PuzzleSDL/bridge.h
	gcc -c PuzzleSDL/source.c -o PuzzleSDL/source.o

clean:
	rm -f *.o PuzzleSDL/*.o jeu
