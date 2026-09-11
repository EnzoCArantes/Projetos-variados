#include "arvores.hpp"
#include "reposicao.hpp"

Reposicao::Reposicao():Entidade(), timestamp(-1){};
Reposicao::Reposicao(int id, int timestamp):Entidade(id), timestamp(timestamp){};

int Reposicao::get_timestamp() const{
    return timestamp;
}

void Reposicao::print_dados(const int& posicao, bool recursao) const{
    if(recursao){// LR
        std::cout<<"LR resultado_"<<posicao<<" reposicao "<<this->get_id()<<" timestamp "<<timestamp<<std::endl;
        int nova_posicao = 0;
        Arvore* arvore = this->get_arvore();
        if(arvore != nullptr){
            arvore->print_arvore(arvore->get_raiz(), nova_posicao);
            std::cout<<std::endl;
        }
    }
}