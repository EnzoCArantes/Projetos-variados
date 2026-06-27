#ifndef ENTIDADE_HPP
#define ENTIDADE_HPP

class Arvore;

class Entidade{
private:
    int id;
    Arvore* arvore;
public:
    Entidade();
    Entidade(int new_id);

    Arvore* get_arvore() const;
    int get_id() const;

    void inserir_entidade(Entidade* entidade);
    void atualizar_no(int identificador, int quantidade);
    
    virtual void print_dados(const int& posicao, bool recursao) const = 0;
};

#endif