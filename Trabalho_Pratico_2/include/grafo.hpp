#ifndef GRAFO_H
#define GRAFO_H

#include "entidade.hpp"
#include "dicionario.hpp"

struct No_encadeado{
    int identificador = -1;
    char especializacao = '!';
    No_encadeado* prox = nullptr,* prev = nullptr;
};

struct Raiz_no{
    int identificador = -1;
    char especializacao = '!';
    No_encadeado* cabeca = nullptr;
    Raiz_no* prox = nullptr;
};
/* 

RN -> Raiz_no
NO -> No_encadeado
=======================================
RN ---- NO ---- NO ---- NO ---- nullptr
 |
RN ---- NO ---- nullptr
 |
RN ---- NO ---- NO ---- nullptr
 |
RN ---- nullptr
 |
RN ---- NO ---- nullptr
 |
nullptr

*/

void limpar_lista(Raiz_no* raiz_head){
    while(raiz_head != nullptr){
            No_encadeado* buffer = raiz_head->cabeca;
            while(buffer->prox != nullptr){
                buffer = buffer->prox;
            }//BUFFER AGORA E O ULTIMO NO DA LISTA
            while(buffer != nullptr){
                No_encadeado* novo_buffer = buffer->prev;
                delete buffer;
                buffer = novo_buffer;
            }
            Raiz_no* raiz_buffer = raiz_head->prox;
            delete raiz_head;
            raiz_head = raiz_buffer;
        }
}

class Grafo{
private:
    Dicionario* dicionario;

    char representacao, especializacao;

    bool** matriz_adjacencia;
    int tamanho_matriz, ocupacao_matriz;

    Raiz_no* lista_adjacencia_head;
    Raiz_no* lista_adjacencia_usuario_end;
    Raiz_no* lista_adjacencia_tail;
    

public:
    Grafo(char representacao, char especializacao, Dicionario* dicionario);
    ~Grafo();

    void mudar_representacao(char nova_representacao);

    void add_entidade(int identificador, char especializacao);

    void set_relacao(int ident_1, char espec_1, int ident_2, char espec_2, bool relacao);

    int* IDs_interessados_em(int identificador) const;
    int* IDs_seguidos_por(int identificador) const;

    int interesse_de_em(int ident_1, int ident_2) const;
    int relacao_seguimento_de(int ident_1, int ident_2) const;
    int* IDs_amigos_de(int identificador) const;

    int num_interessados_em(int identificador) const;
};



#endif