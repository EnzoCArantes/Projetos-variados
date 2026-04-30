#ifndef GRAFO_H
#define GRAFO_H

#include "entidade.hpp"

struct No_encadeado{
    int identificador = -1;
    char especializacao = '!';
    No_encadeado* prox = nullptr;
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

class Grafo{
private:
    char representacao;
    bool** matriz_adjacencia;
    Raiz_no* lista_adjacencia_head; 
    Raiz_no* lista_adjacencia_tail;
    

public:
    Grafo();
    ~Grafo();

    void mudar_representacao(char nova_representacao);

    void add_entidade(int identificador, char especializacao);

    void set_relacao(int ident_1, int ident_2, bool relacao);

    int* IDs_interessados_em(int identificador) const;
    int* IDs_seguidos_por(int identificador) const;

    int interesse_de_em(int ident_1, int ident_2) const;
    int relacao_seguimento_de(int ident_1, int ident_2) const;
    int* IDs_amigos_de(int identificador) const;

    int num_interessados_em(int identificador) const;
};



#endif