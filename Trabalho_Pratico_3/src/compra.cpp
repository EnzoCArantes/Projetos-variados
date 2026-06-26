#include "arvores.hpp"
#include "compra.hpp"

Compra::Compra():Entidade(), timestamp(-1), id_usuario(-1){};
Compra::Compra(int id, int timestamp, int id_usuario):Entidade(id), timestamp(timestamp), id_usuario(id_usuario){};

int Compra::get_timestamp() const{
    return timestamp;
}
int Compra::get_id_usuario() const{
    return id_usuario;
}

void Compra::print_dados(const int& posicao, bool recursao) const{
    if(recursao){//LC
        std::cout<<"LC resultado_"<<posicao<<" compra "<<this->get_id()<<" timestamp "<<timestamp<<" usuario "<<id_usuario<<std::endl;
        int nova_posicao = 0;
        Arvore* arvore = this->get_arvore();
        if(arvore != nullptr){
            arvore->print_arvore(arvore->get_raiz(), nova_posicao);
            std::cout<<std::endl;
        }
    }
}
