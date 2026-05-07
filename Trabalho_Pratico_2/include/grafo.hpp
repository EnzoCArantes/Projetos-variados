#ifndef GRAFO_H
#define GRAFO_H

#include "entidade.hpp"
#include "dicionario.hpp"

struct tupla_retorno{
    int indice_matriz = -1;
    Raiz_no* raiz_no = nullptr;
};

struct No_matriz{
    int identificador_linha = -1;
    char espec_linha = '!';
    int identificador_coluna = -1;
    char espec_coluna = '!';
    bool relacao = false;
};

struct No_inteiro{
    int valor = 0;
    No_inteiro* prox = nullptr;
};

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

void limpar_lista(Raiz_no* raiz_head);

class Grafo{
private:
    Dicionario* dicionario;

    char representacao;

    No_matriz** matriz_adjacencia;
    int tamanho_matriz, ocupacao_matriz;

    Raiz_no* lista_adjacencia_head;
    Raiz_no* lista_adjacencia_usuario_end;
    Raiz_no* lista_adjacencia_tail;
    
    int num_usuarios, num_temas;
public:
    Grafo();
    Grafo(char representacao, Dicionario* dicionario);
    ~Grafo();

    void mudar_representacao(char nova_representacao);

    tupla_retorno* add_entidade(int identificador, char especializacao);

    void set_relacao(int ident_1, char espec_1, int ident_2, char espec_2, bool relacao);

    int* IDs_seguidores_de(int identificador) const; //SO SE APLICA A USUARIOS
    int* IDs_seguidos_por(int identificador) const; //SO SE APLICA A USUARIOS

    int interesse_de_em(int ident_1, char espec_1, int ident_2, char espec_2) const; //SE APLICA A USUARIOS && TEMAS
    int relacao_seguimento_de(int ident_1, int ident_2) const; //SO SE APLICA A USUARIOS
    int* IDs_amigos_de(int identificador) const; //SO SE APLICA A USUARIOS

    int num_interessados_em(int identificador) const; //SO SE APLICA A TEMAS
};



#endif