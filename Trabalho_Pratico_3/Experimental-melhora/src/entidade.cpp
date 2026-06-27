#include "arvores.hpp"
#include "entidade.hpp"
#include <iostream>

Entidade::Entidade():id(-1), arvore(nullptr){};

Entidade::Entidade(int id):id(id), arvore(nullptr){};

Arvore* Entidade::get_arvore() const{
    return arvore;
}

int Entidade::get_id() const{
    return id;
}

void Entidade::inserir_entidade(Entidade* entidade){
    if(entidade == nullptr){
        std::cout<<"ERRO: ENTIDADE = nullptr - Entidade::inserir_entidade"<<std::endl;
        return;
    }

    if(arvore == nullptr){
        arvore = new Arvore(true);
    }
    arvore->inserir_no(entidade->get_id(), entidade, nullptr, nullptr, arvore->get_raiz());
}

void Entidade::atualizar_no(int identificador, int quantidade){
    No_arvore_quantificavel* no = (No_arvore_quantificavel*)arvore->buscar_no(identificador, arvore->get_raiz());
    no->quantidade += quantidade;
}