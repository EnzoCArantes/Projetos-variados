#include "entidade.hpp"

Entidade::Entidade(): identificador(-1), nome("ENTIDADE_INVALIDA"){}

Entidade::Entidade(int identificador, std::string nome): identificador(identificador), nome(nome){}

int Entidade::get_identificador() const{
    return this->identificador;
}

std::string Entidade::get_nome() const{
    return this->nome;
}