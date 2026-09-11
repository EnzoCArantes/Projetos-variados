#ifndef AUXILIAR_H
#define AUXILIAR_H

#include <cmath>
#include "usuario.hpp"
#include "tema.hpp"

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

struct tupla_retorno{
    int indice_matriz = -1;
    Raiz_no* raiz_no = nullptr;
};

struct dados_usuario{
    Usuario* usuario = nullptr;
    Raiz_no* no = nullptr;
    int indice_matriz = -1;
};
struct dados_tema{
    Tema* tema = nullptr;
    Raiz_no* no = nullptr;
    int indice_matriz = -1;
};

void quick_sort(int* vetor_inicial, int tamanho_vetor);

#endif