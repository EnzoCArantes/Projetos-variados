#ifndef REPOSICAO_HPP
#define REPOSICAO_HPP

#include "entidade.hpp"
#include <iostream>

class Reposicao: public Entidade{
private:
    int timestamp;
public:
    Reposicao();
    Reposicao(int id, int timestamp);

    int get_timestamp() const;

    virtual void print_dados(const int& posicao, bool recursao) const override;
};


#endif