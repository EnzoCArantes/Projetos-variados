CC=g++
CFLAGS=-std=c++11 -Wall
SRC_DIR=src
INCLUDE_DIR=include
OBJ_DIR=obj
BIN_DIR=bin

all: tp1.out

$(OBJ_DIR)/acao.o: $(INCLUDE_DIR)/acao.hpp $(SRC_DIR)/acao.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/acao.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/acao.o

$(OBJ_DIR)/cliente.o: $(INCLUDE_DIR)/cliente.hpp $(INCLUDE_DIR)/acao.hpp $(SRC_DIR)/cliente.cpp $(SRC_DIR)/acao.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/cliente.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/cliente.o

$(OBJ_DIR)/consulta.o:	$(INCLUDE_DIR)/consulta.hpp $(INCLUDE_DIR)/acao.hpp $(SRC_DIR)/consulta.cpp $(SRC_DIR)/acao.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/consulta.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/consulta.o

$(OBJ_DIR)/main.o: $(INCLUDE_DIR)/acao.hpp $(INCLUDE_DIR)/cliente.hpp $(SRC_DIR)/main.cpp $(SRC_DIR)/acao.cpp $(SRC_DIR)/cliente.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/main.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/main.o

tp1.out: $(OBJ_DIR)/acao.o $(OBJ_DIR)/cliente.o $(OBJ_DIR)/consulta.o $(OBJ_DIR)/main.o
	$(CC) $(CFLAGS) $(OBJ_DIR)/acao.o $(OBJ_DIR)/cliente.o $(OBJ_DIR)/consulta.o $(OBJ_DIR)/main.o -o $(BIN_DIR)/tp1.out

clean:
	rm -f $(BIN_DIR)/tp1.out $(OBJ_DIR)/*.o