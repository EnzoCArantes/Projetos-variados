#include "arvores.hpp"
#include "produto.hpp"

Produto::Produto():Entidade(), preco(-1), estoque(-1), nome("NULO"), categoria("NULA"), marca("NULA"), condicao("NULA"){};
Produto::Produto(int id, float preco, int estoque, std::string nome, std::string categoria, std::string marca, std::string condicao):Entidade(id), preco(preco), estoque(estoque), nome(nome), categoria(categoria), marca(marca), condicao(condicao){};

std::string Produto::get_nome() const{
    return nome;
}
std::string Produto::get_categoria() const{
    return categoria;
}
std::string Produto::get_marca() const{
    return marca;
}
std::string Produto::get_condicao() const{
    return condicao;
}
float Produto::get_preco() const{
    return preco;
}
int Produto::get_estoque() const{
    return estoque;
}

void Produto::mudar_estoque(int mudanca){
    estoque += mudanca;
}

void Produto::print_dados(const int& posicao, bool recursao) const{
    if(recursao){//LP
        std::cout<<"LP resultado_"<<posicao<<" produto "<<this->get_id()<<" "<<nome<<" "<<preco<<" "<<estoque<<" "<<categoria<<" "<<marca<<" "<<condicao<<std::endl;
        int nova_posicao = 0;
        Arvore* arvore = this->get_arvore();
        if(arvore != nullptr){
            arvore->print_arvore(arvore->get_raiz(), nova_posicao);
            std::cout<<std::endl;
        }
    }
    else{//LU ou LC ou LR
        if(posicao != 1){
            std::cout<<" ";
        }
        std::cout<<"produto_"<<posicao<<" "<<this->get_id()<<" ";
    }
}