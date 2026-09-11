#ifndef ARVORES_HPP
#define ARVORES_HPP

#include <iostream>

class Entidade;

class No_arvore{
public:
    No_arvore();
    No_arvore* no_esq,* no_dir;
    int id, altura, balanc;
    Entidade* entidade;
};

class No_arvore_quantificavel: public No_arvore{
public:
    No_arvore_quantificavel();
    int quantidade;
};

class Arvore{
private:
    bool arvore_quantificavel;
    No_arvore* raiz;

    
    void calcular_balanceamento(No_arvore* atual);
    void calcular_altura(No_arvore* atual);
    No_arvore* get_sucessor(No_arvore* avo, No_arvore* pai, No_arvore* atual);
public:

    void destruir_arvore(No_arvore* no);
    void limpar_arvore(No_arvore* no);
    void resetar_raiz();

    void copiar_arvore(Arvore* nova_arvore, No_arvore* atual) const;
    
    Arvore();
    Arvore(bool quantificavel);
    ~Arvore();

    No_arvore* get_raiz() const;

    void inserir_no(int identificador, Entidade* entidade, No_arvore* avo, No_arvore* pai, No_arvore* atual);
    void remover_no(int identificador, No_arvore* avo, No_arvore* pai, No_arvore* atual);
    void atualizar_no(int identificador, int quantidade);
    int get_quantidade_no(int identificador) const;

    void rotacionar_esq(No_arvore* pai, No_arvore* atual);
    void rotacionar_dir(No_arvore* pai, No_arvore* atual);
    
    Entidade* buscar_entidade(int identificador, No_arvore* atual) const;
    No_arvore* buscar_no(int identificador, No_arvore* atual) const;

    void print_arvore(No_arvore* atual, int& posicao) const;
    void interseccao_arvores(const Arvore* arvore2, No_arvore* avo, No_arvore* pai, No_arvore* atual);
};

class No_Super_Arvore{
public:
    No_Super_Arvore();
    No_Super_Arvore* no_esq,* no_dir;
    int altura, balanc;
    Arvore* arvore;
    
    char espec;

    virtual bool operator>(const No_Super_Arvore* no2) const = 0;
    virtual bool operator<(const No_Super_Arvore* no2) const = 0;
};

class No_Super_Arvore_String: public No_Super_Arvore{
public:
    No_Super_Arvore_String();
    std::string id;
    virtual bool operator>(const No_Super_Arvore* no2) const override;
    virtual bool operator<(const No_Super_Arvore* no2) const override;
};

class No_Super_Arvore_Int: public No_Super_Arvore{
public:
    No_Super_Arvore_Int();
    int id;
    virtual bool operator>(const No_Super_Arvore* no2) const override;
    virtual bool operator<(const No_Super_Arvore* no2) const override;
};

class Super_Arvore{
private:
    char especializacao;
    No_Super_Arvore* raiz;

    void destruir_arvore(No_Super_Arvore* no);
    void limpar_arvore(No_Super_Arvore* no);

    void calcular_balanceamento(No_Super_Arvore* atual);
    void calcular_altura(No_Super_Arvore* atual);
public:
    Super_Arvore();
    Super_Arvore(char especializacao);
    ~Super_Arvore();

    No_Super_Arvore* get_raiz() const;

    void inserir_no(int identificador, Arvore* Arvore, No_Super_Arvore* avo, No_Super_Arvore* pai, No_Super_Arvore* atual);
    void inserir_no(std::string identificador, Arvore* Arvore, No_Super_Arvore* avo, No_Super_Arvore* pai, No_Super_Arvore* atual);
    char inserir_no(No_Super_Arvore* novo_no, No_Super_Arvore* avo, No_Super_Arvore* pai, No_Super_Arvore* atual);

    void rotacionar_esq(No_Super_Arvore* pai, No_Super_Arvore* atual);
    void rotacionar_dir(No_Super_Arvore* pai, No_Super_Arvore* atual);
    
    Arvore* buscar_arvore(int identificador, No_Super_Arvore* atual) const;
    Arvore* buscar_arvore(std::string identificador, No_Super_Arvore* atual) const;
    Arvore* buscar_arvore(No_Super_Arvore* no_buscado, No_Super_Arvore* atual) const;

    int get_altura_arvore() const;
    void contar_elementos_arvore(int& contador, No_Super_Arvore* atual) const;
};

#endif