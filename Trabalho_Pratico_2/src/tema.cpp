#include "tema.hpp"

Tema::Tema():Entidade(-1, "TEMA_INVALIDO"), tipo('!'){}

Tema::Tema(int identificador, std::string nome, char tipo):Entidade(identificador, nome), tipo(tipo){
    this->num_temas++;
}

void Tema::print_dados() const{
    std::cout<<"Tema "<<this->get_identificador()<<" : "<<this->get_nome()<<std::endl;
}

char Tema::get_tipo() const{
    return this->tipo;
}