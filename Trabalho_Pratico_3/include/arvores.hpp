#ifndef ARVORES_HPP
#define ARVORES_HPP

#include "auxiliar.hpp"

class Entidade;

struct No_arvore{
    No_arvore* no_esq = nullptr,* no_dir = nullptr;
    int id = -1;
    Entidade* entidade;

    int altura = 0, balanc = 0;
};

class Arvore{
private:
    No_arvore* raiz;
    void destruir_arvore(No_arvore* no);
    void limpar_arvore(No_arvore* no);

    void calcular_balanceamento(No_arvore* atual);
    void calcular_altura(No_arvore* atual);
    No_arvore* get_sucessor(No_arvore* avo, No_arvore* pai, No_arvore* atual);
public:
    Arvore();
    ~Arvore();

    void inserir_no(int identificador, Entidade* entidade, No_arvore* avo, No_arvore* pai, No_arvore* atual);
    void remover_no(int identificador, No_arvore* avo, No_arvore* pai, No_arvore* atual);

    void rotacionar_esq(No_arvore* pai, No_arvore* atual);
    void rotacionar_dir(No_arvore* pai, No_arvore* atual);
    
    Entidade* buscar_entidade(int identificador, No_arvore* atual) const;
    void print_arvore(No_arvore* atual, int& posicao) const;

};


struct No_Super_Arvore{
    No_Super_Arvore* no_esq,* no_dir;
    int id;
    Arvore* arvore;

    int altura = -1, alt_esq = -1, alt_dir = -1, balanc = 0;
};

class Super_Arvore{
private:
    No_Super_Arvore raiz;

public:
    Super_Arvore();
    ~Super_Arvore();

    void inserir_no(int identificador, No_Super_Arvore avo, No_Super_Arvore pai);
    Arvore* buscar_arvore(int index) const;

    void rotacionar_esq(No_Super_Arvore* no);
    void rotacionar_dir(No_Super_Arvore* no);
};

#endif