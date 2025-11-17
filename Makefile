C_files= main.c ticket.c user.c train.c

OBJ_files= main.o ticket.o user.o train.o

all: $(OBJ_files)
	gcc $(OBJ_files) -o ticketing.exe
	clear
	@echo Train Ticket Application has been compiled.

%.o: %.c
	gcc -c $< -o $@

run: all
	./ticketing.exe

clean:
	rm -rf $(OBJ_files) ticketing.exe