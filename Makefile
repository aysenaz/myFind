CC = gcc
CFLAGS = -Wall -Wextra -g
OBJ = main.o search.o regex.o 

all: myFind

myFind: $(OBJ)
	$(CC) $(CFLAGS) -o myFind $(OBJ)

clean:
	rm -f *.o myFind