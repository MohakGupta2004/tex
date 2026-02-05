build:
	gcc ./src/main.c -o ./bin/txc
run:
	gcc ./src/main.c ./src/terminal.c -Wextra -o ./bin/txc
	./bin/txc
