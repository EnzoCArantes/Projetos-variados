#ifndef CLIENTE_H
#define CLIENTE_H

#include "acao.hpp"

class Cliente{
public:

    Cliente();
    Cliente(int ident);

    ~Cliente();

    int* get_acoes() const;

    int get_num_acoes() const;

    int get_size_vet_acoes() const;

    int get_identificador() const;

    Cliente* get_prox_cliente() const;
    void set_prox_cliente(Cliente* prox);

    void add_acao(int ident);
    void rem_acao(int ident);

private:
    int identificador, num_acoes, size_vetor_acoes;
    int* acoes;

    Cliente* prox_cliente;
};


#endif