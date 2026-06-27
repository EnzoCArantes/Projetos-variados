CC=g++
CFLAGS=-std=c++11 -Wall
SRC_DIR=src
INCLUDE_DIR=include
OBJ_DIR=obj
BIN_DIR=bin

all: tp3.out


$(OBJ_DIR)/entidade.o: $(INCLUDE_DIR)/entidade.hpp $(SRC_DIR)/entidade.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/entidade.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/entidade.o

$(OBJ_DIR)/usuario.o: $(INCLUDE_DIR)/entidade.hpp $(INCLUDE_DIR)/usuario.hpp $(SRC_DIR)/entidade.cpp $(SRC_DIR)/usuario.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/usuario.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/usuario.o

$(OBJ_DIR)/produto.o: $(INCLUDE_DIR)/entidade.hpp $(INCLUDE_DIR)/produto.hpp $(SRC_DIR)/entidade.cpp $(SRC_DIR)/produto.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/produto.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/produto.o

$(OBJ_DIR)/compra.o: $(INCLUDE_DIR)/entidade.hpp $(INCLUDE_DIR)/compra.hpp $(SRC_DIR)/entidade.cpp $(SRC_DIR)/compra.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/compra.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/compra.o

$(OBJ_DIR)/reposicao.o: $(INCLUDE_DIR)/entidade.hpp $(INCLUDE_DIR)/reposicao.hpp $(SRC_DIR)/entidade.cpp $(SRC_DIR)/reposicao.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/reposicao.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/reposicao.o

$(OBJ_DIR)/arvores.o: $(INCLUDE_DIR)/arvores.hpp $(SRC_DIR)/arvores.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/arvores.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/arvores.o

$(OBJ_DIR)/main.o: $(INCLUDE_DIR)/entidade.hpp $(INCLUDE_DIR)/usuario.hpp $(INCLUDE_DIR)/produto.hpp $(INCLUDE_DIR)/compra.hpp $(INCLUDE_DIR)/reposicao.hpp $(INCLUDE_DIR)/arvores.hpp $(SRC_DIR)/entidade.cpp $(SRC_DIR)/usuario.cpp $(SRC_DIR)/produto.cpp $(SRC_DIR)/compra.cpp $(SRC_DIR)/reposicao.cpp $(SRC_DIR)/arvores.cpp $(SRC_DIR)/main.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/main.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/main.o

tp3.out: $(OBJ_DIR)/entidade.o $(OBJ_DIR)/usuario.o $(OBJ_DIR)/produto.o $(OBJ_DIR)/compra.o $(OBJ_DIR)/reposicao.o $(OBJ_DIR)/arvores.o $(OBJ_DIR)/main.o
	$(CC) $(CFLAGS) $(OBJ_DIR)/entidade.o $(OBJ_DIR)/usuario.o $(OBJ_DIR)/produto.o $(OBJ_DIR)/compra.o $(OBJ_DIR)/reposicao.o $(OBJ_DIR)/arvores.o $(OBJ_DIR)/main.o -o $(BIN_DIR)/tp3.out

clean:
	rm -f $(BIN_DIR)/tp3.out $(OBJ_DIR)/*.o