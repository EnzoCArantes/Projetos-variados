#ifndef ENTIDADE_H
#define ENTIDADE_H

#include <iostream>

class Entidade{
private:
    int identificador;
    std::string nome;

public:
    Entidade();
    Entidade(int identificador, std::string nome);

    int get_identificador() const;

    std::string get_nome() const;

    virtual void print_dados() const = 0;
};


#endif