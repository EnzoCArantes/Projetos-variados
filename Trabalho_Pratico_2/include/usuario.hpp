#ifndef USUARIO_H
#define USUARIO_H

#include <iostream>
#include "entidade.hpp"

class Usuario: public Entidade{
private:
    int idade;
    
public:
    static int num_usuarios;

    Usuario();
    Usuario(int ident, int idade, std::string nome);


    int get_idade() const;
};



#endif