build:
	gcc -o tty_yahtzee main.c rng.c dice.c E_VAR.c score.c hands.c display.c -lncurses
clean:
	rm tty_yahtzee