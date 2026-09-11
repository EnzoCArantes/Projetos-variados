CC=g++
CFLAGS=-std=c++11 -Wall
SRC_DIR=src
INCLUDE_DIR=include
OBJ_DIR=obj
BIN_DIR=bin

all: tp2.out


$(OBJ_DIR)/entidade.o: $(INCLUDE_DIR)/entidade.hpp $(SRC_DIR)/entidade.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/entidade.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/entidade.o

$(OBJ_DIR)/usuario.o: $(INCLUDE_DIR)/entidade.hpp $(INCLUDE_DIR)/usuario.hpp $(SRC_DIR)/entidade.cpp $(SRC_DIR)/usuario.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/usuario.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/usuario.o

$(OBJ_DIR)/tema.o: $(INCLUDE_DIR)/entidade.hpp $(INCLUDE_DIR)/tema.hpp $(SRC_DIR)/entidade.cpp $(SRC_DIR)/tema.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/tema.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/tema.o

$(OBJ_DIR)/auxiliar.o: $(INCLUDE_DIR)/auxiliar.hpp $(INCLUDE_DIR)/usuario.hpp $(INCLUDE_DIR)/tema.hpp $(SRC_DIR)/auxiliar.cpp $(SRC_DIR)/usuario.cpp $(SRC_DIR)/tema.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/auxiliar.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/auxiliar.o

$(OBJ_DIR)/dicionario.o: $(INCLUDE_DIR)/usuario.hpp $(INCLUDE_DIR)/tema.hpp $(INCLUDE_DIR)/auxiliar.hpp $(INCLUDE_DIR)/dicionario.hpp $(SRC_DIR)/usuario.cpp $(SRC_DIR)/tema.cpp $(SRC_DIR)/auxiliar.cpp $(SRC_DIR)/dicionario.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/dicionario.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/dicionario.o

$(OBJ_DIR)/grafo.o: $(INCLUDE_DIR)/dicionario.hpp $(INCLUDE_DIR)/entidade.hpp $(INCLUDE_DIR)/grafo.hpp $(INCLUDE_DIR)/auxiliar.hpp $(SRC_DIR)/dicionario.cpp $(SRC_DIR)/entidade.cpp $(SRC_DIR)/grafo.cpp $(SRC_DIR)/auxiliar.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/grafo.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/grafo.o

$(OBJ_DIR)/main.o: $(INCLUDE_DIR)/usuario.hpp $(SRC_DIR)/usuario.cpp $(INCLUDE_DIR)/tema.hpp $(SRC_DIR)/tema.cpp $(INCLUDE_DIR)/entidade.hpp $(SRC_DIR)/entidade.cpp $(INCLUDE_DIR)/grafo.hpp $(SRC_DIR)/grafo.cpp $(INCLUDE_DIR)/dicionario.hpp $(SRC_DIR)/dicionario.cpp $(INCLUDE_DIR)/auxiliar.hpp $(SRC_DIR)/auxiliar.cpp $(SRC_DIR)/main.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/main.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/main.o

tp2.out: $(OBJ_DIR)/entidade.o $(OBJ_DIR)/usuario.o $(OBJ_DIR)/tema.o $(OBJ_DIR)/dicionario.o $(OBJ_DIR)/grafo.o $(OBJ_DIR)/auxiliar.o $(OBJ_DIR)/main.o
	$(CC) $(CFLAGS) $(OBJ_DIR)/entidade.o $(OBJ_DIR)/usuario.o $(OBJ_DIR)/tema.o $(OBJ_DIR)/dicionario.o $(OBJ_DIR)/grafo.o $(OBJ_DIR)/auxiliar.o $(OBJ_DIR)/main.o -o $(BIN_DIR)/tp2.out

clean:
	rm -f $(BIN_DIR)/tp2.out $(OBJ_DIR)/*.o