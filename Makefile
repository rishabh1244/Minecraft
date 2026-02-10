CC = gcc
CFLAGS = -Iinclude -Iexternal/glad/include 
LIBS = -lglfw -lGL -ldl -lm

SRC = src/*.c external/glad/src/glad.c 


app: $(SRC)
	$(CC) $(SRC) -o out $(CFLAGS) $(LIBS)

clean:
	rm -f app
