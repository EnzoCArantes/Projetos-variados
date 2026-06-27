#include "arvores.hpp"
#include "usuario.hpp"

Usuario::Usuario(): Entidade(), idade(-1), nome("NULO"), cidade("NULA"), estado("NULO"), nacionalidade("NULA"){};

Usuario::Usuario(int id, int idade, std::string nome, std::string cidade, std::string estado, std::string nacionalidade): Entidade(id), idade(idade), nome(nome), cidade(cidade), estado(estado), nacionalidade(nacionalidade){};

std::string Usuario::get_nome() const{
    return nome;
};

std::string Usuario::get_cidade() const{
    return cidade;
};

std::string Usuario::get_estado() const{
    return estado;
};

std::string Usuario::get_nacionalidade() const{
    return nacionalidade;
};

int Usuario::get_idade() const{
    return idade;
}

void Usuario::print_dados(const int& posicao, bool recursao) const{
    if(recursao){//LU
        std::cout<<"LU resultado_"<<posicao<<" usuario "<<this->get_id()<<" "<<nome<<" "<<idade<<" "<<cidade<<" "<<estado<<" "<<nacionalidade<<std::endl;
        int nova_posicao = 0;
        Arvore* arvore = this->get_arvore();
        if(arvore != nullptr){
            arvore->print_arvore(arvore->get_raiz(), nova_posicao);
            std::cout<<std::endl;
        }
    }
    else{//LP
        if(posicao > 1){
            std::cout<<" ";
        }
        std::cout<<"usuario_"<<posicao<<" "<<this->get_id()<<" ";
    }
}