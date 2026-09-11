#ifndef USUARIO_HPP
#define USUARIO_HPP

#include "entidade.hpp"
#include <iostream>

class Usuario: public Entidade{
private:
    std::string nome, cidade, estado, nacionalidade;
    int idade;
public:
    Usuario();
    Usuario(int id, int idade, std::string nome, std::string cidade, std::string estado, std::string nacionalidade);

    std::string get_nome() const;
    std::string get_cidade() const;
    std::string get_estado() const;
    std::string get_nacionalidade() const;
    int get_idade() const;
    
    virtual void print_dados(const int& posicao, bool recursao) const override;
};

#endif