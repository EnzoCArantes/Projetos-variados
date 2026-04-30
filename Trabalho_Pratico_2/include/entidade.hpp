#ifndef ENTIDADE_H
#define ENTIDADE_H

#include <iostream>

class Entidade{
private:
    int identificador;
    std::string nome;

    Entidade();
    Entidade(int identificador, std::string nome);
public:
    int get_identificador() const;

    std::string get_nome() const;
};


#endif