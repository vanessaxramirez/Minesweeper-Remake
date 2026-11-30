all: main
	
main: main.c input.c board.c game.c
	gcc -o main main.c input.c board.c game.c
	
