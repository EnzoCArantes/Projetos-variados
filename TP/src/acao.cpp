#include "acao.h"

Acao::Acao(){
    this->identificador = -1;
    this->precos_size = nullptr;
    this->precos = nullptr;
    this->prox_acao = nullptr;
}

Acao::Acao(int ident, int &w){
    this->identificador = ident;
    this->precos = new int[w]; //Histórico de precos jamais precisa conter mais que w valores
    this->precos_size = &w; //Tamanho maximo do historico de valores
    for(int i=0; i<w; i++){
        this->precos[i] = -1;
    }
    this->prox_acao = nullptr;
    this->num_acoes++;
}

Acao::~Acao(){
    delete this->precos;
}

int Acao::get_preco(int index) const{
    if(this->precos_size == nullptr){
        return -2; //Acao nao foi inicializada corretamente
    }
    if(index < 0 || index >= *this->precos_size){
        return -1; //Tentativa de acessar preco fora do historico
    }
    else{
        return precos[index];
    }
}

void Acao::set_preco(int valor){
    for(int i=0; i<*this->precos_size; i++){
        if(this->precos[i] == -1){
            this->precos[i] = valor;
            return;
        }
    }
    //Não encontrou nenhuma posição com valor -1 AKA todas as posições do vetor estão ocupadas
    for(int j=0; j<(*this->precos_size) - 1; j++){
        this->precos[j] = this->precos[j+1];
    }
    this->precos[(*this->precos_size)-1] = valor;
    //'Arreda' historico, criando espaco para o novo valor e descartando o mais antigo
}

int Acao::get_identificador() const{
    return this->identificador;
}

Acao* Acao::get_prox_acao() const{
    return this->prox_acao;
}

void Acao::set_prox_acao(Acao* prox){
    this->prox_acao = prox;
}

int Acao::get_num_acoes() const{
    return this->num_acoes;
}

void Acao::set_num_acoes(int numero){
    this->num_acoes = numero;
}

void Acao::cotacao(int valor){
    if(valor < 0){
        return; //Tentativa de armazenar um preco invalido
    }
    else{
        Acao::set_preco(valor);
    }
}