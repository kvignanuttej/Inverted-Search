CC = gcc
SRC = $(wildcard *.c)
OBJ = $(SRC:.c=.o)

inverted_search : $(OBJ)
	$(CC) $(OBJ) -o invsearch
%.o : %.c
	$(CC) -c $< -o $@
clean :
	rm -f *.o invsearch
