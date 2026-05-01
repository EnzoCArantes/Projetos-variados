#include "grafo.hpp"

Grafo::Grafo(char representacao, char especializacao, Dicionario* dicionario):representacao(representacao), especializacao(especializacao), dicionario(dicionario){
    this->altura_matriz = 1;
    this->largura_matriz = 1;
    this->ocupacao_altura_matriz = 0;
    this->ocupacao_largura_matriz = 0;

    this->matriz_adjacencia = nullptr;

    this->lista_adjacencia_head = nullptr;
    this->lista_adjacencia_usuario_end = nullptr;
    this->lista_adjacencia_tail = nullptr;
}
Grafo::~Grafo(){
    if(this->representacao == 'M'){
        for(int i=0; i<this->altura_matriz; i++){
            delete matriz_adjacencia[i];
        }
        delete matriz_adjacencia;
    }
    else{
        delete this->lista_adjacencia_head;
        delete this->lista_adjacencia_tail;
    }
}

void Grafo::add_entidade(int identificador, char especializacao){
    if(this->especializacao == 'T'){ //MATRIZ NAO QUADRADA, TEMAS NAS LINHAS, USUARIOS NAS COLUNAS
        if(this->representacao == 'M'){
            if(this->ocupacao_altura_matriz == 0 && this->ocupacao_largura_matriz == 0){
                this->matriz_adjacencia = new bool*[1];
                this->matriz_adjacencia[0] = new bool[1]{false};
            }
            if(this->ocupacao_altura_matriz == this->altura_matriz){
                bool** buffer = new bool*[this->altura_matriz * 2];
                for(int i=0; i<this->altura_matriz; i++){
                    buffer[i] = this->matriz_adjacencia[i];
                }
                for(int i=this->altura_matriz; i<this->altura_matriz * 2; i++){
                    buffer[i] = new bool[this->largura_matriz]{false};
                }
                delete this->matriz_adjacencia;
                this->matriz_adjacencia = buffer;
                this->altura_matriz *= 2;
            }
            if(this->ocupacao_largura_matriz == this->largura_matriz){
                for(int i=0; i<this->altura_matriz; i++){
                    bool* buffer = new bool[this->largura_matriz*2]{false};
                    for(int z=0; z<this->largura_matriz; z++){
                        buffer[z] = this->matriz_adjacencia[i][z];
                    }
                    delete this->matriz_adjacencia[i];
                    this->matriz_adjacencia[i] = buffer;
                }
                this->largura_matriz *= 2;
            }//REDIMENSOES FEITAS, CASO NECESSARIO
            if(especializacao == 'T'){
                this->ocupacao_altura_matriz++;
            }
            else if(especializacao == 'U'){
                this->ocupacao_largura_matriz++;
            }
            else{
                std::cout<<"ESPECIALIZACAO INESPERADA: "<<especializacao<<" - add_entidade"<<std::endl;
            }
        }
        else if(this->representacao == 'L'){
            if(this->lista_adjacencia_head == nullptr){
                this->lista_adjacencia_head = new Raiz_no;
                this->lista_adjacencia_head->identificador = identificador;
                this->lista_adjacencia_head->especializacao = especializacao;
                this->lista_adjacencia_tail = this->lista_adjacencia_head;
                if(especializacao == 'U'){
                    this->lista_adjacencia_usuario_end = this->lista_adjacencia_head;
                }//PRIMEIRA ENTIDADE DA LISTA INSERIDA
                return;
            }
            if(this->lista_adjacencia_usuario_end == nullptr){
                if(especializacao == 'U'){
                    Raiz_no* buffer = new Raiz_no;
                    buffer->identificador = identificador;
                    buffer->especializacao = especializacao;
                    buffer->prox = this->lista_adjacencia_head;
                    this->lista_adjacencia_head = buffer;
                    this->lista_adjacencia_usuario_end = buffer; //PRIMEIRO USUARIO INSERIDO, USUARIO_END APONTA CORRETAMENTE
                }
                else if(especializacao == 'T'){
                    this->lista_adjacencia_tail->prox = new Raiz_no;
                    this->lista_adjacencia_tail = this->lista_adjacencia_tail->prox;
                    this->lista_adjacencia_tail->identificador = identificador;
                    this->lista_adjacencia_tail->especializacao = especializacao;
                }
                return;
            }
            if(especializacao == 'U'){
                Raiz_no* buffer = new Raiz_no;
                buffer->prox = this->lista_adjacencia_usuario_end->prox;
                this->lista_adjacencia_usuario_end->prox = buffer;
                this->lista_adjacencia_usuario_end = buffer;
                buffer->especializacao = especializacao;
                buffer->identificador = identificador;
            }
            else if(especializacao == 'T'){
                this->lista_adjacencia_tail->prox = new Raiz_no;
                this->lista_adjacencia_tail = this->lista_adjacencia_tail->prox;
                this->lista_adjacencia_tail->identificador = identificador;
                this->lista_adjacencia_tail->especializacao = especializacao;
            }
        }
    }
    else if(this->especializacao == 'S'){//MATRIZ NECESSARIAMENTE QUADRADA, SOMENTE USUARIOS PRESENTES
        if(this->representacao == 'M'){
            if(this->ocupacao_altura_matriz == 0 && this->ocupacao_largura_matriz == 0){
                this->matriz_adjacencia = new bool*[1];
                this->matriz_adjacencia[0] = new bool[1]{false};
            }
            if(this->ocupacao_altura_matriz == this->altura_matriz){
                bool** buffer = new bool*[this->altura_matriz * 2];
                for(int i=0; i<this->altura_matriz*2; i++){
                    buffer[i] = new bool[this->altura_matriz * 2]{false};
                    for(int z=0; (z<this->altura_matriz) && (i<this->altura_matriz); z++){
                        buffer[i][z] = this->matriz_adjacencia[i][z];
                    }
                    if(i < this->altura_matriz){
                        delete this->matriz_adjacencia[i];
                    }
                }
                delete this->matriz_adjacencia;
                this->matriz_adjacencia = buffer;
                this->altura_matriz *= 2;
            }//REDIMENSAO FEITA, CASO NECESSARIO
            this->ocupacao_altura_matriz++;
        }
        else if(this->representacao = 'L'){
            if(this->lista_adjacencia_head == nullptr){
                this->lista_adjacencia_head = new Raiz_no;
                this->lista_adjacencia_head->identificador = identificador;
                this->lista_adjacencia_head->especializacao = especializacao;
                this->lista_adjacencia_tail = this->lista_adjacencia_head;
                return;//PRIMEIRA ENTIDADE DA LISTA INSERIDA
            }
            this->lista_adjacencia_tail->prox = new Raiz_no;
            this->lista_adjacencia_tail = this->lista_adjacencia_tail->prox;
            this->lista_adjacencia_tail->identificador = identificador;
            this->lista_adjacencia_tail->especializacao = especializacao;
        }
    }
}