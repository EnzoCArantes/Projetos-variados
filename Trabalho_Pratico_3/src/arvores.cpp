#include "arvores.hpp"
#include "entidade.hpp"
#include <iostream>

void Arvore::destruir_arvore(No_arvore* no){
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
    if(no->no_esq != nullptr){
        destruir_arvore(no->no_esq);
    }
    if(no->no_dir != nullptr){
        destruir_arvore(no->no_dir);
    }
    delete no;
    return;
}

void Arvore::calcular_balanceamento(No_arvore* atual){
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
    if(atual->no_dir == nullptr){//NÓ FOLHA
        if(pai != nullptr){
            pai->no_esq = atual->no_dir;
        }
        return atual;
    }
}

Arvore::Arvore(): raiz(nullptr){
};
Arvore::~Arvore(){
    limpar_arvore(raiz);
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
            raiz = new No_arvore;
            raiz->entidade = entidade;
            raiz->id = identificador;
            return;
        }
        std::cout<<"ERRO: ATUAL = nullptr - Arvore::inserir_no"<<std::endl;
        return;
    }

    if(identificador < atual->id){
        if(atual->no_esq == nullptr){//TEM ESPAÇO, ESTOU NA FOLHA
            No_arvore* buffer = new No_arvore;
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
            No_arvore* buffer = new No_arvore;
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
        std::cout<<"ERRO: BALANCEAMENTO DE UM NÓ ERA EM MÓDULO MAIOR QUE 2 - Arvore::get_sucessor"<<std::endl;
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
    else{
        if(atual->no_dir == nullptr){
            if(pai != nullptr){
                if(pai->no_dir == atual){
                    pai->no_dir == atual->no_esq;
                }
                else if(pai->no_esq == atual){
                    pai->no_esq == atual->no_esq;
                }
                else{
                    std::cout<<"ERRO: ATUAL NÃO É FILHO DO PAI - Arvore::remover_no"<<std::endl;
                    return;
                }
                atual = pai->no_esq;
                if(atual == nullptr){
                    return;
                }
            }
            else{//ESTOU REMOVENDO A RAIZ
                raiz = atual->no_esq;
            }
        }
        else{
            No_arvore* sucessor = get_sucessor(pai, atual, atual->no_dir);
            atual->id = sucessor->id;
            atual->entidade = sucessor->entidade;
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
        std::cout<<"ERRO: BALANCEAMENTO DE UM NÓ ERA EM MÓDULO MAIOR QUE 2 - Arvore::get_sucessor"<<std::endl;
        return;
    }
};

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
        return;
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

void Arvore::print_arvore(No_arvore* atual, int& posicao) const{
    if(atual == nullptr){
        std::cout<<"ERRO: ATUAL = nullptr - Arvore::print_arvore"<<std::endl;
        return;
    }

    if(atual->no_esq != nullptr){
        print_arvore(atual->no_esq, posicao);
    }
    posicao++;
    atual->entidade->print_dados(posicao);
    if(atual->no_dir != nullptr){
        print_arvore(atual->no_dir, posicao);
    }
};