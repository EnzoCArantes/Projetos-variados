#ifndef TEMA_H
#define TEMA_H

#include <iostream>
#include "entidade.hpp"


class Tema: public Entidade{
private:
    char tipo;

public:
    static int num_temas;
    
    Tema();
    Tema(int ident, std::string nome, char tipo);

    virtual void print_dados() const override;

    char get_tipo() const;
};



#endif