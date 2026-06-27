#ifndef PRODUTO_HPP
#define PRODUTO_HPP

#include "entidade.hpp"
#include <iostream>

class Produto: public Entidade{
private:
    std::string nome, categoria, marca, condicao;
    int estoque;
    float preco;
public:
    Produto();
    Produto(int id, float preco, int estoque, std::string nome, std::string categoria, std::string marca, std::string condicao);

    std::string get_nome() const;
    std::string get_categoria() const;
    std::string get_marca() const;
    std::string get_condicao() const;

    float get_preco() const;
    int get_estoque() const;
    
    void mudar_estoque(int mudanca);

    virtual void print_dados(const int& posicao, bool recursao) const override;
};


#endif