#include "dicionario.hpp"

Dicionario::Dicionario(){
    this->tamanho_vetor_usuarios = 1;
    this->ocupacao_vetor_usuarios = 0;
    this->usuarios = new dados_usuario;

    this->tamanho_vetor_temas = 1;
    this->ocupacao_vetor_temas = 0;
    this->temas = new dados_tema;
}

Dicionario::~Dicionario(){
    delete[] this->usuarios;
    delete[] this->temas;
}

void Dicionario::delete_usuarios(){
    for(int i=0; i<ocupacao_vetor_usuarios; i++){
        //std::cout<<"Deletando usuario "<<usuarios[i].usuario->get_nome()<<std::endl;
        delete usuarios[i].usuario;
    }

}
void Dicionario::delete_temas(){
        for(int i=0; i<ocupacao_vetor_temas; i++){
        //std::cout<<"Deletando tema "<<temas[i].tema->get_nome()<<std::endl;
        delete temas[i].tema;
    }
}

void Dicionario::add_usuario(Usuario* new_usuario, tupla_retorno* dados){
    if(new_usuario == nullptr){
        std::cout<<"ERRO: PONTEIRO PARA USUARIO INVALIDO (nullptr) - add_usuario"<<std::endl;
        delete dados;
        return;
    }
    if(dados == nullptr){
        std::cout<<"ERRO: TENTATIVA DE ADICIONAR USUARIO SEM DADOS ASSOCIADOS - add_usuario"<<std::endl;
        delete dados;
        return;
    }

    if(this->ocupacao_vetor_usuarios == this->tamanho_vetor_usuarios){
        dados_usuario* buffer = new dados_usuario[this->tamanho_vetor_usuarios + 5];
        for(int i=0; i<this->tamanho_vetor_usuarios; i++){
            buffer[i] = usuarios[i];
        }
        buffer[this->ocupacao_vetor_usuarios].usuario = new_usuario;
        buffer[this->ocupacao_vetor_usuarios].no = dados->raiz_no;
        buffer[this->ocupacao_vetor_usuarios].indice_matriz = dados->indice_matriz;

        delete usuarios;
        usuarios = buffer;

        this->tamanho_vetor_usuarios += 5;
        this->ocupacao_vetor_usuarios ++;
    }
    else{
        usuarios[this->ocupacao_vetor_usuarios].usuario = new_usuario;
        usuarios[this->ocupacao_vetor_usuarios].no = dados->raiz_no;
        usuarios[this->ocupacao_vetor_usuarios].indice_matriz = dados->indice_matriz;

        this->ocupacao_vetor_usuarios ++;
    }
    delete dados;
}

void Dicionario::add_tema(Tema* new_tema, tupla_retorno* dados){
    if(new_tema == nullptr){
        std::cout<<"ERRO: PONTEIRO PARA TEMA INVALIDO (nullptr) - add_tema"<<std::endl;
        delete dados;
        return;
    }
    if(dados == nullptr){
        std::cout<<"ERRO: TENTATIVA DE ADICIONAR TEMA SEM DADOS ASSOCIADOS - add_tema"<<std::endl;
        delete dados;
        return;
    }

    if(this->ocupacao_vetor_temas == this->tamanho_vetor_temas){
        dados_tema* buffer = new dados_tema[this->tamanho_vetor_temas + 5];
        for(int i=0; i<this->tamanho_vetor_temas; i++){
            buffer[i] = temas[i];
        }
        buffer[this->ocupacao_vetor_temas].tema = new_tema;
        buffer[this->ocupacao_vetor_temas].no = dados->raiz_no;
        buffer[this->ocupacao_vetor_temas].indice_matriz = dados->indice_matriz;

        delete temas;
        temas = buffer;

        this->tamanho_vetor_temas += 5;
        this->ocupacao_vetor_temas ++;
    }
    else{
        temas[this->ocupacao_vetor_temas].tema = new_tema;
        temas[this->ocupacao_vetor_temas].no = dados->raiz_no;
        temas[this->ocupacao_vetor_temas].indice_matriz = dados->indice_matriz;

        this->ocupacao_vetor_temas ++;
    }
    delete dados;
}

Usuario* Dicionario::get_usuario(int indice) const{
    if(indice < 0){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE < 0) - get_usuario"<<std::endl;
        return nullptr;
    }
    else if(indice >= tamanho_vetor_usuarios){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE "<< indice <<" >= tamanho_vetor_usuarios "<< tamanho_vetor_usuarios <<") - get_usuario"<<std::endl;
        return nullptr;
    }
    else{
        return usuarios[indice].usuario;
    }
}

Tema* Dicionario::get_tema(int indice) const{
    if(indice < 0){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE < 0) - get_tema"<<std::endl;
        return nullptr;
    }
    else if(indice >= tamanho_vetor_temas){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE "<< indice <<" >= tamanho_vetor_temas "<< tamanho_vetor_temas <<") - get_tema"<<std::endl;
        return nullptr;
    }
    else{
        return temas[indice].tema;
    }
}

Raiz_no* Dicionario::get_no_usuario(int indice) const{
    if(indice < 0){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE < 0) - get_no_usuario"<<std::endl;
        return nullptr;
    }
    else if(indice >= this->tamanho_vetor_usuarios){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE "<< indice <<" >= tamanho_vetor_usuarios "<< tamanho_vetor_usuarios <<") - get_no_usuario"<<std::endl;
        return nullptr;
    }
    else{
        return this->usuarios[indice].no;
    }
}

Raiz_no* Dicionario::get_no_tema(int indice) const{
    if(indice < 0){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE < 0) - get_no_tema"<<std::endl;
        return nullptr;
    }
    else if(indice >= this->tamanho_vetor_temas){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE "<< indice <<" >= tamanho_vetor_temas "<< tamanho_vetor_temas <<") - get_no_tema"<<std::endl;
        return nullptr;
    }
    else{
        return this->temas[indice].no;
    }
}

int Dicionario::get_indice_usuario(int indice) const{
    if(indice < 0){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE < 0) - get_indice_usuario"<<std::endl;
        return -2;
    }
    else if(indice >= this->tamanho_vetor_usuarios){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE "<< indice <<" >= tamanho_vetor_usuarios "<< tamanho_vetor_usuarios <<") - get_indice_usuario"<<std::endl;
        return -2;
    }
    else{
        return usuarios[indice].indice_matriz;
    }
}

int Dicionario::get_indice_tema(int indice) const{
    if(indice < 0){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE < 0) - get_indice_tema"<<std::endl;
        return -2;
    }
    else if(indice >= this->tamanho_vetor_temas){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE "<< indice <<" >= tamanho_vetor_temas "<< tamanho_vetor_temas <<") - get_indice_tema"<<std::endl;
        return -2;
    }
    else{
        return temas[indice].indice_matriz;
    }
}

void Dicionario::set_no_usuario(int indice, Raiz_no* new_no){
    if(indice < 0){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE < 0) - set_no_usuario"<<std::endl;
        return; 
    }
    else if(indice >= this->tamanho_vetor_usuarios){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE "<< indice <<" >= tamanho_vetor_usuarios "<< tamanho_vetor_usuarios <<") - set_no_usuario"<<std::endl;
        return;
    }
    else{
        this->usuarios[indice].no = new_no;
        return;
    }
}

void Dicionario::set_no_tema(int indice, Raiz_no* new_no){
    if(indice < 0){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE < 0) - set_no_tema"<<std::endl;
        return;
    }
    else if(indice >= this->tamanho_vetor_temas){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE "<< indice <<" >= tamanho_vetor_temas "<< tamanho_vetor_temas <<") - set_no_tema"<<std::endl;
        return;
    }
    else{
        this->temas[indice].no = new_no;
        return;
    }
}

void Dicionario::set_indice_usuario(int indice, int new_indice){
    if(indice < 0){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE < 0) - set_indice_usuario"<<std::endl;
        return;
    }
    else if(indice >= this->tamanho_vetor_usuarios){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE "<< indice <<" >= tamanho_vetor_usuarios "<< tamanho_vetor_usuarios <<") - set_indice_usuario"<<std::endl;
        return;
    }
    else{
        usuarios[indice].indice_matriz = new_indice;
    }
}

void Dicionario::set_indice_tema(int indice, int new_indice){
    if(indice < 0){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE < 0) - set_indice_tema"<<std::endl;
        return;
    }
    else if(indice >= this->tamanho_vetor_temas){
        std::cout<<"INDICE PASSADO INVALIDO (INDICE "<< indice <<" >= tamanho_vetor_temas "<< tamanho_vetor_temas <<") - set_indice_tema"<<std::endl;
        return;
    }
    else{
        temas[indice].indice_matriz = new_indice;
    }
}

int Dicionario::get_num_usuarios() const{
    return this->ocupacao_vetor_usuarios;
}

int Dicionario::get_num_temas() const{
    return this->ocupacao_vetor_temas;
}