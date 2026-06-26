#ifndef COMPRA_HPP
#define COMPRA_HPP

#include "entidade.hpp"
#include <iostream>

class Compra: public Entidade{
private:
    int timestamp, id_usuario;
public:
    Compra();
    Compra(int id, int timestamp, int id_usuario);

    int get_timestamp() const;
    int get_id_usuario() const;

    virtual void print_dados(const int& posicao, bool recursao) const override;
};


#endif