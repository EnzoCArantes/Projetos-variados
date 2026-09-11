#include "arvores.hpp"
#include "entidade.hpp"
#include <iostream>

No_arvore::No_arvore():no_esq(nullptr), no_dir(nullptr), id(-1), altura(0), balanc(0), entidade(nullptr){};
No_arvore_quantificavel::No_arvore_quantificavel():No_arvore(), quantidade(0){};

void Arvore::destruir_arvore(No_arvore* no){
    if(no == nullptr){
        return;
    }
    if(no->no_esq != nullptr){
        destruir_arvore(no->no_esq);
    }
    if(no->no_dir != nullptr){
        destruir_arvore(no->no_dir);
    }
    delete no->entidade;
    delete no;
    return;
}
void Arvore::limpar_arvore(No_arvore* no){
    if(no == nullptr){
        return;
    }
    if(no->no_esq != nullptr){
        limpar_arvore(no->no_esq);
    }
    if(no->no_dir != nullptr){
        limpar_arvore(no->no_dir);
    }
    delete no;
    return;
}
void Arvore::resetar_raiz(){
    raiz = nullptr;
}

void Arvore::copiar_arvore(Arvore* nova_arvore, No_arvore* atual) const{
    if(nova_arvore == nullptr){
        std::cout<<"ERRO: NOVA ARVORE PARA SER COPIADA NULA - Arvore::copiar_arvore"<<std::endl;
        return;
    }
    if(atual == nullptr){
        return;
    }
    nova_arvore->inserir_no(atual->id, atual->entidade, nullptr, nullptr, nova_arvore->get_raiz());
    copiar_arvore(nova_arvore, atual->no_esq);
    copiar_arvore(nova_arvore, atual->no_dir);
}

void Arvore::calcular_balanceamento(No_arvore* atual){
    if(atual == nullptr){
        std::cout<<"ERRO: ATUAL = nullptr - Arvore::calcular_balanceamento"<<std::endl;
        return;
    }
    if(atual->no_dir == nullptr){
        if(atual->no_esq == nullptr){
            atual->balanc = 0;
        }
        else{
            atual->balanc = atual->no_esq->altura + 1;
        }
    }
    else{
        if(atual->no_esq == nullptr){
            atual->balanc = -1 - atual->no_dir->altura;
        }
        else{
            atual->balanc = atual->no_esq->altura - atual->no_dir->altura;
        }
    }      
}

void Arvore::calcular_altura(No_arvore* atual){
    if(atual->no_dir == nullptr){
        if(atual->no_esq == nullptr){
            atual->altura = 0;
        }
        else{
            atual->altura = atual->no_esq->altura+1;
        }
    }
    else{
        if(atual->no_esq == nullptr){
            atual->altura = atual->no_dir->altura+1;
        }
        else{
            if(atual->balanc == -1){
                atual->altura = atual->no_dir->altura+1;
            }
            else{
                atual->altura = atual->no_esq->altura+1;
            }
        }
    }
}

No_arvore* Arvore::get_sucessor(No_arvore* avo, No_arvore* pai, No_arvore* atual){
    if(atual == nullptr){
        return nullptr;
    }
    
    if(atual->no_esq != nullptr){
        No_arvore* retorno = get_sucessor(pai, atual, atual->no_esq);

        int pre_balanc = atual->balanc;

        calcular_balanceamento(atual);  
        
        if(pre_balanc != atual->balanc && atual->balanc == 0){
            atual->altura--;
        }

        if((atual->balanc == 0) || (atual->balanc == -1) || (atual->balanc == 1)){
            return retorno;
        }

        
        if(atual->balanc == 2){
            No_arvore* filho = atual->no_esq;
            if(filho->no_esq == nullptr){
                rotacionar_esq(atual, filho);
            }
            rotacionar_dir(pai, atual);
        }
        else if(atual->balanc == -2){
            No_arvore* filho = atual->no_dir;
            if(filho->no_dir == nullptr){
                rotacionar_dir(atual, filho);
            }
            rotacionar_esq(pai, atual);
        }
        else{
            std::cout<<"ERRO: BALANCEAMENTO DE UM NÓ ERA EM MÓDULO MAIOR QUE 2 - Arvore::get_sucessor"<<std::endl;
            return nullptr;
        }

        return retorno;
    }

    //NÃO E POSSIVEL IR MAIS PARA A ESQUERDA
    if(pai != nullptr){
        if(avo != nullptr){
            pai->no_esq = atual->no_dir;
        }
        else{//PRIMEIRA ITERACAO, EU ESTOU LOGO A DIREITA DO INICIAL
            pai->no_dir = atual->no_dir;
        }
    }
    return atual;
}

Arvore::Arvore(): raiz(nullptr), arvore_quantificavel(false){};
Arvore::Arvore(bool quantificavel): raiz(nullptr), arvore_quantificavel(quantificavel){};
Arvore::~Arvore(){
}

No_arvore* Arvore::get_raiz() const{
    return raiz;
}

void Arvore::inserir_no(int identificador, Entidade* entidade, No_arvore* avo, No_arvore* pai, No_arvore* atual){
    if(identificador < 0){
        std::cout<<"ERRO: IDENTIFICADOR < 0 - Arvore::inserir_no"<<std::endl;
        return;
    }
    if(entidade == nullptr){
        std::cout<<"ERRO: IDENTIFICADOR = nullptr - Arvore::inserir_no"<<std::endl;
        return;
    }
    if(atual == nullptr){
        if(raiz == nullptr){//PRIMEIRO NÓ DA ARVORE
            if(arvore_quantificavel){
                raiz = new No_arvore_quantificavel;
            }
            else{
                raiz = new No_arvore;
            }
            raiz->entidade = entidade;
            raiz->id = identificador;
            return;
        }
        std::cout<<"ERRO: ATUAL = nullptr - Arvore::inserir_no"<<std::endl;
        return;
    }

    if(identificador < atual->id){
        if(atual->no_esq == nullptr){//TEM ESPAÇO, ESTOU NA FOLHA
            No_arvore* buffer;
            if(arvore_quantificavel){
                buffer = new No_arvore_quantificavel;
            }
            else{
                buffer = new No_arvore;
            }
            buffer->id = identificador;
            buffer->entidade = entidade;

            atual->no_esq = buffer;
        }
        else{
            inserir_no(identificador, entidade, pai, atual, atual->no_esq);
        }
    }
    else if(identificador > atual->id){
        if(atual->no_dir == nullptr){//TEM ESPAÇO, ESTOU NA FOLHA
            No_arvore* buffer;
            if(arvore_quantificavel){
                buffer = new No_arvore_quantificavel;
            }
            else{
                buffer = new No_arvore;
            }
            buffer->id = identificador;
            buffer->entidade = entidade;

            atual->no_dir = buffer;
        }
        else{
            inserir_no(identificador, entidade, pai, atual, atual->no_dir);
        }
    }
    else{
        std::cout<<"ERRO: IDENTIFICADOR = atual->identificador - Arvore::inserir_no"<<std::endl;
        return;
    }
    
    int pre_balanc = atual->balanc;

    calcular_balanceamento(atual);  
    
    if(pre_balanc != atual->balanc && pre_balanc == 0){
        atual->altura++;
    }

    if((atual->balanc == 0) || (atual->balanc == -1) || (atual->balanc == 1)){
        return;
    }

    
    if(atual->balanc == 2){
        No_arvore* filho = atual->no_esq;
        if(filho->no_esq == nullptr){
            rotacionar_esq(atual, filho);
        }
        rotacionar_dir(pai, atual);
    }
    else if(atual->balanc == -2){
        No_arvore* filho = atual->no_dir;
        if(filho->no_dir == nullptr){
            rotacionar_dir(atual, filho);
        }
        rotacionar_esq(pai, atual);
    }
    else{
        std::cout<<"ERRO: BALANCEAMENTO DE UM NÓ ERA EM MÓDULO MAIOR QUE 2 - Arvore::inserir_no"<<std::endl;
        return;
    }
};

void Arvore::remover_no(int identificador, No_arvore* avo, No_arvore* pai, No_arvore* atual){
    if(atual == nullptr){
        std::cout<<"ERRO: NÓ A REMOVER NÃO ENCONTRADO - Arvore::remover_no"<<std::endl;
        return;
    }
    if(identificador < 0){
        std::cout<<"ERRO: IDENTIFICADOR < 0 - Arvore::remover_no"<<std::endl;
        return;
    }

    if(identificador < atual->id){
        remover_no(identificador, pai, atual, atual->no_esq);
    }
    else if(identificador > atual->id){
        remover_no(identificador, pai, atual, atual->no_dir);
    }
    else{//Encontrei o ID que quero remover
        if(atual->no_dir == nullptr){//No nao tem sucessor
            if(pai != nullptr){
                if(pai->no_dir == atual){
                    pai->no_dir = atual->no_esq;
                }
                else if(pai->no_esq == atual){
                    pai->no_esq = atual->no_esq;
                }
                else{
                    std::cout<<"ERRO: ATUAL NÃO É FILHO DO PAI - Arvore::remover_no"<<std::endl;
                    return;
                }
                delete atual;
                return;//Só mexi para cima do meu filho, portanto nao preciso checar se ele continua seguindo as regras
            }
            else{//ESTOU REMOVENDO A RAIZ
                raiz = atual->no_esq;
                delete atual;
                return;//Só mexi para cima do meu filho, portanto nao preciso checar se ele continua seguindo as regras
            }
        }
        else{
            No_arvore* sucessor = get_sucessor(nullptr, atual, atual->no_dir);
            atual->id = sucessor->id;
            atual->entidade = sucessor->entidade;
            delete sucessor;
        }
    }

    int pre_balanc = atual->balanc;

    calcular_balanceamento(atual);  
    
    if(pre_balanc != atual->balanc && atual->balanc == 0){
        atual->altura--;
    }

    if((atual->balanc == 0) || (atual->balanc == -1) || (atual->balanc == 1)){
        return;
    }

    
    if(atual->balanc == 2){
        No_arvore* filho = atual->no_esq;
        if(filho->no_esq == nullptr){
            rotacionar_esq(atual, filho);
        }
        rotacionar_dir(pai, atual);
    }
    else if(atual->balanc == -2){
        No_arvore* filho = atual->no_dir;
        if(filho->no_dir == nullptr){
            rotacionar_dir(atual, filho);
        }
        rotacionar_esq(pai, atual);
    }
    else{
        std::cout<<"ERRO: BALANCEAMENTO DE UM NÓ ERA EM MÓDULO MAIOR QUE 2 - Arvore::remover_no"<<std::endl;
        return;
    }
};

void Arvore::atualizar_no(int identificador, int quantidade){
    if(!arvore_quantificavel){
        std::cout<<"ERRO: TENTATIVA DE MUDAR VALOR DE QUANTIDADE EM ARVORE NAO QUANTIFICAVEL - Arvore::atualizar_no"<<std::endl;
        return;
    }
    if(identificador < 0){
        std::cout<<"ERRO: IDENTIFICADOR < 0 - Arvore::atualizar_no"<<std::endl;
        return;
    }
    No_arvore* no_buscado = buscar_no(identificador, raiz);
    if(no_buscado == nullptr){
        std::cout<<"ERRO: NAO FOI ENCONTRADO NO COM ID "<<identificador<<" - Arvore::atualizar_no"<<std::endl;
        return;
    }
    ((No_arvore_quantificavel*)no_buscado)->quantidade += quantidade;
}

int Arvore::get_quantidade_no(int identificador) const{
    if(!arvore_quantificavel){
        std::cout<<"ERRO: TENTATIVA DE ACESSAR VALOR DE QUANTIDADE EM ARVORE NAO QUANTIFICAVEL - Arvore::get_quantidade_no"<<std::endl;
        return -1;
    }
    if(identificador < 0){
        std::cout<<"ERRO: IDENTIFICADOR < 0 - Arvore::get_quantidade_no"<<std::endl;
        return -1;
    }
    No_arvore* no_buscado = buscar_no(identificador, raiz);
    if(no_buscado == nullptr){
        std::cout<<"ERRO: NAO FOI ENCONTRADO NO COM ID "<<identificador<<" - Arvore::get_quantidade_no"<<std::endl;
        return -1;
    }
    return ((No_arvore_quantificavel*)no_buscado)->quantidade;
}

void Arvore::rotacionar_esq(No_arvore* pai, No_arvore* atual){
    if(atual == nullptr){
        std::cout<<"ERRO: ATUAL = nullptr - Arvore::rotacionar_esq"<<std::endl;
        return;
    }

    No_arvore* filho = atual->no_dir;
    if(pai == nullptr){//OCORRE QUANDO ROTACIONAR SOBRE RAIZ
        atual->no_dir = filho->no_esq;
        filho->no_esq = atual;
        raiz = filho;

        calcular_balanceamento(atual);
        calcular_altura(atual);

        calcular_balanceamento(filho);
        calcular_altura(filho);
        return;
    }
    if(pai->no_esq == atual){
        pai->no_esq = filho;
        atual->no_dir = filho->no_esq;
        filho->no_esq = atual;

        calcular_balanceamento(atual);
        calcular_altura(atual);

        calcular_balanceamento(filho);
        calcular_altura(filho);

        calcular_balanceamento(pai);
        calcular_altura(pai);
    }
    else if(pai->no_dir == atual){
        pai->no_dir = filho;
        atual->no_dir = filho->no_esq;
        filho->no_esq = atual;

        calcular_balanceamento(atual);
        calcular_altura(atual);

        calcular_balanceamento(filho);
        calcular_altura(filho);

        calcular_balanceamento(pai);
        calcular_altura(pai);
    }
    else{
        std::cout<<"ERRO: ATUAL NÃO É FILHO DO PAI - Arvore::rotacionar_esq"<<std::endl;
        return;
    }
};

void Arvore::rotacionar_dir(No_arvore* pai, No_arvore* atual){
    if(atual == nullptr){
        std::cout<<"ERRO: ATUAL = nullptr - Arvore::rotacionar_dir"<<std::endl;
        return;
    }

    No_arvore* filho = atual->no_esq;
    if(pai == nullptr){//OCORRE QUANDO ROTACIONAR SOBRE RAIZ
        atual->no_esq = filho->no_dir;
        filho->no_dir = atual;
        raiz = filho;

        calcular_balanceamento(atual);
        calcular_altura(atual);

        calcular_balanceamento(filho);
        calcular_altura(filho);
        return;
    }
    if(pai->no_esq == atual){
        pai->no_esq = filho;
        atual->no_esq = filho->no_dir;
        filho->no_dir = atual;
        
        calcular_balanceamento(atual);
        calcular_altura(atual);

        calcular_balanceamento(filho);
        calcular_altura(filho);

        calcular_balanceamento(pai);
        calcular_altura(pai);
    }
    else if(pai->no_dir == atual){
        pai->no_dir = filho;
        atual->no_esq = filho->no_dir;
        filho->no_dir = atual;

        calcular_balanceamento(atual);
        calcular_altura(atual);

        calcular_balanceamento(filho);
        calcular_altura(filho);

        calcular_balanceamento(pai);
        calcular_altura(pai);
    }
    else{
        std::cout<<"ERRO: ATUAL NÃO É FILHO DO PAI - Arvore::rotacionar_dir"<<std::endl;
        return;
    }
};

Entidade* Arvore::buscar_entidade(int identificador, No_arvore* atual) const{
    if(identificador < 0){
        std::cout<<"ERRO: IDENTIFICADOR < 0 - Arvore::buscar_entidade"<<std::endl;
        return nullptr;
    }
    if(atual == nullptr){
        return nullptr;
    }
    
    if(atual->id > identificador){
        return buscar_entidade(identificador, atual->no_esq);
    }
    else if(atual->id < identificador){
        return buscar_entidade(identificador, atual->no_dir);
    }
    else{
        return atual->entidade;
    }
};

No_arvore* Arvore::buscar_no(int identificador, No_arvore* atual) const{
    if(identificador < 0){
        std::cout<<"ERRO: IDENTIFICADOR < 0 - Arvore::buscar_no"<<std::endl;
        return nullptr;
    }
    if(atual == nullptr){
        return nullptr;
    }

    if(identificador < atual->id){
        return buscar_no(identificador, atual->no_esq);
    }
    else if(identificador > atual->id){
        return buscar_no(identificador, atual->no_dir);
    }
    else{
        return atual;
    }
}

void Arvore::print_arvore(No_arvore* atual, int& posicao) const{
    if(atual == nullptr){
        std::cout<<"ERRO: ATUAL = nullptr - Arvore::print_arvore"<<std::endl;
        return;
    }

    if(atual->no_esq != nullptr){
        print_arvore(atual->no_esq, posicao);
    }
    posicao++;
    if(arvore_quantificavel){
        atual->entidade->print_dados(posicao, false);
        std::cout<<((No_arvore_quantificavel*)atual)->quantidade;
    }
    else{
        atual->entidade->print_dados(posicao, true);
    }
    if(atual->no_dir != nullptr){
        print_arvore(atual->no_dir, posicao);
    }
};

void Arvore::interseccao_arvores(const Arvore* arvore2, No_arvore* avo, No_arvore* pai, No_arvore* atual){
    if(arvore2 == nullptr){
        std::cout<<"AVISO: TENTATIVA DE COMPARASSAO COM ARVORE NULA - Arvore::interseccao_arvores"<<std::endl;
        limpar_arvore(raiz);
        return;
    }
    if(atual == nullptr){
        return;
    }
    interseccao_arvores(arvore2, pai, atual, atual->no_esq);
    interseccao_arvores(arvore2, pai, atual, atual->no_dir);
    if(arvore2->buscar_entidade(atual->id, arvore2->get_raiz()) == nullptr){//NAO FOI ENCONTRADA ENTIDADE NA 2A ARVORE
        remover_no(atual->id, avo, pai, atual);
    }

}

/*===============================================================
FIM DA ARVORE PADRAO
===============================================================*/

No_Super_Arvore::No_Super_Arvore():no_esq(nullptr), no_dir(nullptr), altura(0), balanc(0), arvore(nullptr), espec('N'){};

No_Super_Arvore_String::No_Super_Arvore_String():No_Super_Arvore(), id("INDEFINIDO"){};
bool No_Super_Arvore_String::operator>(const No_Super_Arvore* no2) const{
    return ((this->id) > (((No_Super_Arvore_String*)no2)->id));
}
bool No_Super_Arvore_String::operator<(const No_Super_Arvore* no2) const{
    return ((this->id) < (((No_Super_Arvore_String*)no2)->id));
}

No_Super_Arvore_Int::No_Super_Arvore_Int():No_Super_Arvore(), id(-1){};
bool No_Super_Arvore_Int::operator>(const No_Super_Arvore* no2) const{
    return ((this->id) > (((No_Super_Arvore_Int*)no2)->id));
}
bool No_Super_Arvore_Int::operator<(const No_Super_Arvore* no2) const{
    return ((this->id) < (((No_Super_Arvore_Int*)no2)->id));
}

void Super_Arvore::destruir_arvore(No_Super_Arvore* no){
    if(no == nullptr){
        return;
    }
    if(no->no_esq != nullptr){
        destruir_arvore(no->no_esq);
    }
    if(no->no_dir != nullptr){
        destruir_arvore(no->no_dir);
    }
    delete no->arvore;
    delete no;
    return;
}
void Super_Arvore::limpar_arvore(No_Super_Arvore* no){
    if(no == nullptr){
        return;
    }
    if(no->no_esq != nullptr){
        limpar_arvore(no->no_esq);
    }
    if(no->no_dir != nullptr){
        limpar_arvore(no->no_dir);
    }
    delete no;
    return;
}

void Super_Arvore::calcular_balanceamento(No_Super_Arvore* atual){
    if(atual->no_dir == nullptr){
        if(atual->no_esq == nullptr){
            atual->balanc = 0;
        }
        else{
            atual->balanc = atual->no_esq->altura + 1;
        }
    }
    else{
        if(atual->no_esq == nullptr){
            atual->balanc = -1 - atual->no_dir->altura;
        }
        else{
            atual->balanc = atual->no_esq->altura - atual->no_dir->altura;
        }
    }      
}

void Super_Arvore::calcular_altura(No_Super_Arvore* atual){
    if(atual->no_dir == nullptr){
        if(atual->no_esq == nullptr){
            atual->altura = 0;
        }
        else{
            atual->altura = atual->no_esq->altura+1;
        }
    }
    else{
        if(atual->no_esq == nullptr){
            atual->altura = atual->no_dir->altura+1;
        }
        else{
            if(atual->balanc == -1){
                atual->altura = atual->no_dir->altura+1;
            }
            else{
                atual->altura = atual->no_esq->altura+1;
            }
        }
    }
}

Super_Arvore::Super_Arvore():raiz(nullptr), especializacao('i'){};
Super_Arvore::Super_Arvore(char especializacao):raiz(nullptr), especializacao(especializacao){};
Super_Arvore::~Super_Arvore(){
    //limpar_arvore(raiz);
}


No_Super_Arvore* Super_Arvore::get_raiz() const{
    return raiz;
}

void Super_Arvore::inserir_no(int identificador, Arvore* arvore,  No_Super_Arvore* avo, No_Super_Arvore* pai, No_Super_Arvore* atual){
    if(especializacao != 'i'){
        std::cout<<"ERRO: TENTATIVA DE INSERCAO DE IDENTIFICADOR NÃO INT EM SUPER ARVORE ESPECIALIZADA EM INT - Super_Arvore::inserir_no"<<std::endl;
        return;
    }
    if(identificador < 0){
        std::cout<<"ERRO: IDENTIFICADOR < 0 - Super_Arvore::inserir_no"<<std::endl;
    }
    if(arvore == nullptr){
        std::cout<<"ERRO: ARVORE = nullptr - Super_Arvore::inserir_no"<<std::endl;
        return;
    }
    No_Super_Arvore_Int* novo_no = new No_Super_Arvore_Int;
    novo_no->id = identificador;
    novo_no->arvore = arvore;
    novo_no->espec = 'i';
    inserir_no(novo_no, avo, pai, atual);
}
void Super_Arvore::inserir_no(std::string identificador, Arvore* arvore,  No_Super_Arvore* avo, No_Super_Arvore* pai, No_Super_Arvore* atual){
    if(especializacao != 's'){
        std::cout<<"ERRO: TENTATIVA DE INSERCAO DE IDENTIFICADOR NÃO STRING EM SUPER ARVORE ESPECIALIZADA EM STRING - Super_Arvore::inserir_no"<<std::endl;
        return;
    }
    if(arvore == nullptr){
        std::cout<<"ERRO: ARVORE = nullptr - Super_Arvore::inserir_no"<<std::endl;
        return;
    }
    No_Super_Arvore_String* novo_no = new No_Super_Arvore_String;
    novo_no->id = identificador;
    novo_no->arvore = arvore;
    novo_no->espec = 's';
    inserir_no(novo_no, avo, pai, atual);
}
char Super_Arvore::inserir_no(No_Super_Arvore* novo_no, No_Super_Arvore* avo, No_Super_Arvore* pai, No_Super_Arvore* atual){
    if(novo_no == nullptr){
        std::cout<<"ERRO: NOVO_NO = nullptr - Super_Arvore::inserir_no"<<std::endl;
        return 'N';
    }
    if(atual == nullptr){
        if(raiz == nullptr){//PRIMEIRO NÓ DA ARVORE
            raiz = novo_no;
            return 'P';
        }
        std::cout<<"ERRO: ATUAL = nullptr - Super_Arvore::inserir_no"<<std::endl;
        return 'N';
    }

    char retorno, retorno_filho = 'x';

    if(novo_no->espec == 'i'){
        No_Super_Arvore_Int* novo_no_i = (No_Super_Arvore_Int*)novo_no;
        No_Super_Arvore_Int* atual_i = (No_Super_Arvore_Int*)atual;

        if(novo_no_i->id < atual_i->id){
            if(atual->no_esq == nullptr){//TEM ESPAÇO, ESTOU NA FOLHA
                atual->no_esq = novo_no;
            }
            else{
                retorno_filho = inserir_no(novo_no, pai, atual, atual->no_esq);
            }
            retorno = 'E';
        }
        else if(novo_no_i->id > atual_i->id){
            if(atual->no_dir == nullptr){//TEM ESPAÇO, ESTOU NA FOLHA
                atual->no_dir = novo_no;
            }
            else{
                retorno_filho = inserir_no(novo_no, pai, atual, atual->no_dir);
            }
            retorno = 'D';
        }
        else{
            std::cout<<"ERRO: IDENTIFICADOR = atual->identificador - Super_Arvore::inserir_no"<<std::endl;
            return 'N';
        }
    }
    else if(novo_no->espec = 's'){
        No_Super_Arvore_String* novo_no_s = (No_Super_Arvore_String*)novo_no;
        No_Super_Arvore_String* atual_s = (No_Super_Arvore_String*)atual;

        if(novo_no_s->id < atual_s->id){
            if(atual->no_esq == nullptr){//TEM ESPAÇO, ESTOU NA FOLHA
                std::cout<<"~~~~~ INSERIU NO '"<<novo_no_s->id<<"' A ESQUERDA DE '"<<atual_s->id<<"' ~~~~~"<<std::endl;
                atual->no_esq = novo_no;
            }
            else{
                retorno_filho = inserir_no(novo_no, pai, atual, atual->no_esq);
            }
            retorno = 'E';
        }
        else if(novo_no_s->id > atual_s->id){
            if(atual->no_dir == nullptr){//TEM ESPAÇO, ESTOU NA FOLHA
                std::cout<<"~~~~~ INSERIU NO '"<<novo_no_s->id<<"' A DIREITA DE '"<<atual_s->id<<"' ~~~~~"<<std::endl;
                atual->no_dir = novo_no;
            }
            else{
                retorno_filho = inserir_no(novo_no, pai, atual, atual->no_dir);
            }
            retorno = 'D';
        }
        else{
            std::cout<<"ERRO: IDENTIFICADOR = atual->identificador - Super_Arvore::inserir_no"<<std::endl;
            return 'N';
        }
    }
    else{

    }
    
    
    int pre_balanc = atual->balanc;

    calcular_balanceamento(atual);  
    
    if(pre_balanc != atual->balanc && pre_balanc == 0){
        atual->altura++;
    }

    if((atual->balanc == 0) || (atual->balanc == -1) || (atual->balanc == 1)){
        std::cout<<"~~|~|~~ BALANCEAMENTO ESTAVA NOS CONFORMES ("<<atual->balanc<<") ~~|~|~~"<<std::endl;
        return retorno;
    }

    
    if(atual->balanc == 2){
        No_Super_Arvore* filho = atual->no_esq;
        if(retorno_filho == 'D'){
            rotacionar_esq(atual, filho);
        }
        rotacionar_dir(pai, atual);
    }
    else if(atual->balanc == -2){
        No_Super_Arvore* filho = atual->no_dir;
        if(retorno_filho == 'E'){
            rotacionar_dir(atual, filho);
        }
        rotacionar_esq(pai, atual);
    }
    else{
        std::cout<<"~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!"<<std::endl;
        std::cout<<"~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!"<<std::endl<<std::endl;
        std::cout<<"ERRO: BALANCEAMENTO DE UM NÓ ERA EM MÓDULO MAIOR QUE 2 - Super_Arvore::inserir_no"<<std::endl<<std::endl;
        std::cout<<"~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!"<<std::endl;
        std::cout<<"~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!~!"<<std::endl;
        //!!!!!   APARENTEMENTE A ARVORE NAO ESTA BALANCEADA   !!!!!
        return 'N';
    }
    return retorno;
};

void Super_Arvore::rotacionar_esq(No_Super_Arvore* pai, No_Super_Arvore* atual){
    if(atual == nullptr){
        std::cout<<"ERRO: ATUAL = nullptr - Super_Arvore::rotacionar_esq"<<std::endl;
        return;
    }

    std::cout<<"~~/~/~~ ROTACIONOU A ESQUERDA ~~/~/~~"<<std::endl;

    No_Super_Arvore* filho = atual->no_dir;
    if(pai == nullptr){//OCORRE QUANDO ROTACIONAR SOBRE RAIZ
        atual->no_dir = filho->no_esq;
        filho->no_esq = atual;
        raiz = filho;

        calcular_balanceamento(atual);
        calcular_altura(atual);

        calcular_balanceamento(filho);
        calcular_altura(filho);
        return;
    }
    if(pai->no_esq == atual){
        pai->no_esq = filho;
        atual->no_dir = filho->no_esq;
        filho->no_esq = atual;

        calcular_balanceamento(atual);
        calcular_altura(atual);

        calcular_balanceamento(filho);
        calcular_altura(filho);

        calcular_balanceamento(pai);
        calcular_altura(pai);
    }
    else if(pai->no_dir == atual){
        pai->no_dir = filho;
        atual->no_dir = filho->no_esq;
        filho->no_esq = atual;

        calcular_balanceamento(atual);
        calcular_altura(atual);

        calcular_balanceamento(filho);
        calcular_altura(filho);

        calcular_balanceamento(pai);
        calcular_altura(pai);
    }
    else{
        std::cout<<"ERRO: ATUAL NÃO É FILHO DO PAI - Super_Arvore::rotacionar_esq"<<std::endl;
        return;
    }
};

void Super_Arvore::rotacionar_dir(No_Super_Arvore* pai, No_Super_Arvore* atual){
    if(atual == nullptr){
        std::cout<<"ERRO: ATUAL = nullptr - Super_Arvore::rotacionar_dir"<<std::endl;
        return;
    }

    std::cout<<"~~/~/~~ ROTACIONOU A DIREITA ~~/~/~~"<<std::endl;

    No_Super_Arvore* filho = atual->no_esq;
    if(pai == nullptr){//OCORRE QUANDO ROTACIONAR SOBRE RAIZ
        atual->no_esq = filho->no_dir;
        filho->no_dir = atual;
        raiz = filho;

        calcular_balanceamento(atual);
        calcular_altura(atual);

        calcular_balanceamento(filho);
        calcular_altura(filho);
        return;
    }
    if(pai->no_esq == atual){
        pai->no_esq = filho;
        atual->no_esq = filho->no_dir;
        filho->no_dir = atual;
        
        calcular_balanceamento(atual);
        calcular_altura(atual);

        calcular_balanceamento(filho);
        calcular_altura(filho);

        calcular_balanceamento(pai);
        calcular_altura(pai);
    }
    else if(pai->no_dir == atual){
        pai->no_dir = filho;
        atual->no_esq = filho->no_dir;
        filho->no_dir = atual;

        calcular_balanceamento(atual);
        calcular_altura(atual);

        calcular_balanceamento(filho);
        calcular_altura(filho);

        calcular_balanceamento(pai);
        calcular_altura(pai);
    }
    else{
        std::cout<<"ERRO: ATUAL NÃO É FILHO DO PAI - Super_Arvore::rotacionar_dir"<<std::endl;
        return;
    }
};


Arvore* Super_Arvore::buscar_arvore(int identificador, No_Super_Arvore* atual) const{
    if(especializacao != 'i'){
        std::cout<<"ERRO: TENTATIVA DE BUSCA DE IDENTIFICADOR NÃO INT EM SUPER ARVORE ESPECIALIZADA EM INT - Super_Arvore::buscar_arvore"<<std::endl;
        return nullptr;
    }
    if(identificador < 0){
        std::cout<<"ERRO: IDENTIFICADOR < 0 - Super_Arvore::buscar_arvore"<<std::endl;
        return nullptr;
    }
    else if(atual == nullptr){
        return nullptr;
    }
    No_Super_Arvore_Int* no_buscado = new No_Super_Arvore_Int;
    no_buscado->id = identificador;
    no_buscado->espec = 'i';
    return buscar_arvore(no_buscado, atual);
}
Arvore* Super_Arvore::buscar_arvore(std::string identificador, No_Super_Arvore* atual) const{
    if(especializacao != 's'){
        std::cout<<"ERRO: TENTATIVA DE BUSCA DE IDENTIFICADOR NÃO STRING EM SUPER ARVORE ESPECIALIZADA EM STRING - Super_Arvore::buscar_arvore"<<std::endl;
        return nullptr;
    }
    if(atual == nullptr){
        return nullptr;
    }
    No_Super_Arvore_String* no_buscado = new No_Super_Arvore_String;
    no_buscado->id = identificador;
    no_buscado->espec = 's';
    return buscar_arvore(no_buscado, atual);
}
Arvore* Super_Arvore::buscar_arvore(No_Super_Arvore* no_buscado, No_Super_Arvore* atual) const{
    if(no_buscado == nullptr){
        std::cout<<"ERRO: NO_BUSCADO = nullptr - Super_Arvore::buscar_arvore"<<std::endl;
        return nullptr;
    }
    if(atual == nullptr){
        delete no_buscado; //TALVEZ DE BASTANTE ERRADO !!!!!!!!!!!!!!!!!!!!!!!
        return nullptr;
    }

    if(no_buscado->espec == 'i'){
        No_Super_Arvore_Int* no_buscado_i = (No_Super_Arvore_Int*)no_buscado;
        No_Super_Arvore_Int* atual_i = (No_Super_Arvore_Int*)atual;

        if(no_buscado_i->id < atual_i->id){
            return buscar_arvore(no_buscado, atual->no_esq);
        }
        else if(no_buscado_i->id > atual_i->id){
            return buscar_arvore(no_buscado, atual->no_dir);
        }
        else{
            delete no_buscado;
            return atual->arvore;
        }
    }
    else if(no_buscado->espec == 's'){
        No_Super_Arvore_String* no_buscado_s = (No_Super_Arvore_String*)no_buscado;
        No_Super_Arvore_String* atual_s = (No_Super_Arvore_String*)atual;

        if(no_buscado_s->id < atual_s->id){
            return buscar_arvore(no_buscado, atual->no_esq);
        }
        else if(no_buscado_s->id > atual_s->id){
            return buscar_arvore(no_buscado, atual->no_dir);
        }
        else{
            delete no_buscado;
            return atual->arvore;
        }
    }
    else{
        std::cout<<"ERRO: NO BUSCADO NAO FOI INICIALIZADO CORRETAMENTE, ESPEC = N - Super_Arvore::buscar_arvore"<<std::endl;
        return nullptr;
    }
};

int Super_Arvore::get_altura_arvore() const{
    if(raiz == nullptr){
        return -1;
    }
    else{
        return raiz->altura;
    }
}

void Super_Arvore::contar_elementos_arvore(int& contador, No_Super_Arvore* atual) const{
    if(atual == nullptr){
        return;
    }
    contar_elementos_arvore(contador, atual->no_esq);
    contador++;
    contar_elementos_arvore(contador, atual->no_dir);
}