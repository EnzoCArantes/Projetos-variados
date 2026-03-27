#ifndef CLIENTE_H
#define CLIENTE_H

#include "acao.h"

class Cliente{
public:

    Cliente();
    Cliente(int ident);

    ~Cliente();

    int* get_acoes() const;

    void add_acao(int ident);
    void rem_acao(int ident);

private:
    int identificador, num_acoes;
    int* acoes;
};


#endif