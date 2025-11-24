#Compiler options
CC= gcc
CFLAGS= -Wall -I include -g

#Define directories
OBJ_DIR= obj
SRC_DIR= src
BIN_DIR= bin
INC_DIR= include

# Get a list of all .c files in the source directory
SRCS = $(wildcard $(SRC_DIR)/*.c)

# Convert the list of .c files into a list of .o files in the object directory
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

$(BIN_DIR)/hOSpital: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ -lrt

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(INC_DIR)/%.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f ./$(OBJ_DIR)/*
	rm -f ./$(BIN_DIR)/*