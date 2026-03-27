#include "acao.h"
#include "cliente.h"

#include <iostream>
#include <math.h>


using namespace std;

float Ri(Acao* acao, int i){
    return ((acao->get_preco(i))/(acao->get_preco(i-1)))-1;
}

float RET(Acao* acao, int w){ //Metricas[0]
    return (acao->get_preco(w-1)/(acao->get_preco(0))-1);
}

float AVGRET(Acao* acao, int w){ //Metricas[1]
    float sum = 0;
    for(int i=1; i<w; i++){
        sum += Ri(acao, i);
    }
    return sum / (w-1);
}

float STAB(Acao* acao, int w){ //Metricas[2]
    float sum_r = AVGRET(acao, w);

    float sum_v = 0;

    for(int i=1; i<w; i++){
        sum_v += pow((Ri(acao, i) - sum_r), 2);
    }

    float VOLw = sqrt(sum_v/(w-1));

    return 1/(VOLw + 1);
}

float CONS(Acao* acao, int w){ //Metricas[3]
    int sum_fun_ind = 0;
    for(int i=1; i<w; i++){
        if(Ri(acao, i) > 0){
            sum_fun_ind++;
        }
    }
    return (float)sum_fun_ind/(w - 1);
}

int main(){
    string comando;
    Acao* acao_head = nullptr;
    Cliente* cliente_head = nullptr;

    int w = -1;

    bool metricas[4] {false};

    bool metricas_inseridas = false;
    bool acoes_inseridas = false;
    bool clientes_inseridos = false;

    while(cin>>comando){
        if(!metricas_inseridas){
            if(comando != "M"){
                return -1; //Alguma outra instrucao foi dada antes da insercao das metricas
            }
            cin>>w;
            string metr;
            while(cin>>metr){
                if(metr == "A"){ //Todas as metricas foram inseridas e deve-se inserir as acoes
                    metricas_inseridas = true;
                    comando = metr;
                    break;
                }else{
                    if(metr == "RET"){
                        metricas[0] = true;
                    }
                    else if(metr == "AVGRET"){
                        metricas[1] = true;
                    }
                    else if(metr == "STAB"){
                        metricas[2] = true;
                    }
                    else if(metr == "CONS"){
                        metricas[3] = true;
                    }
                    else{
                        return -1; //Entrada não esperada para metr
                    }
                }
            }
        }
        else if(!acoes_inseridas){
            while(comando == "A"){
                int identificador;
                cin>>identificador;
                if(identificador < 0){
                    return -1; //Valor identificador de acao invalido
                }

                if(acao_head == nullptr){
                    acao_head = new Acao(identificador, w);
                }else{
                    Acao* buffer = acao_head;
                    while(buffer->get_prox_acao() != nullptr){
                        if(buffer->get_identificador() == identificador){
                            return -1; //Valor identificador ja existente para outra acao
                        }
                        buffer = buffer->get_prox_acao();
                    }
                    if(buffer->get_identificador() == identificador){
                        return -1; //Valor identificador ja existente para outra acao
                    }
                    buffer->set_prox_acao(new Acao(identificador, w)); 
                }
            }  
            acoes_inseridas = true;
            if(comando != "U"){
                return -1; //Alguma outra instrucao foi dada apos a insercao das acoes
            }
        }
        else if(!clientes_inseridos){
            while(comando == "U"){
                int identificador;
                cin>>identificador;
                if(identificador < 0){
                    return -1; //Valor identificador de acao invalido
                }

                if(cliente_head == nullptr){
                    cliente_head = new Cliente(identificador);
                }else{
                    Cliente* buffer = cliente_head;
                    while(buffer->get_prox_cliente() != nullptr){
                        if(buffer->get_identificador() == identificador){
                            return -1; //Valor identificador ja existente para outro cliente
                        }
                        buffer = buffer->get_prox_cliente();
                    }
                    if(buffer->get_identificador() == identificador){
                        return -1; //Valor identificador ja existente para outro cliente
                    }
                    buffer->set_prox_cliente(new Cliente(identificador)); 
                }
            }  
            clientes_inseridos = true;
        }
        else{
            if(comando == "M" || comando == "A" || comando == "U"){
                return -1; //Entrada de comando invalido; Metricas, Acoes e Clientes todos ja inseridos
            }
            else if(comando == "P"){
                int identificador, preco;
                cin>>identificador>>preco;
                if(identificador < 0 || preco < 0){
                    return -1; //Valor(es) informado(s) invalido(s)
                }
                Acao* buffer = acao_head;
                while(buffer->get_identificador() != identificador){
                    buffer = buffer->get_prox_acao();
                }
                if(buffer == nullptr){
                    return -1; //Identificador informado nao corresponde a nenhuma acao do catalogo
                }
                else{
                    buffer->cotacao(preco);
                }
            }
            else if(comando == "B"){
                int ident_cliente, ident_acao;
                cin>>ident_cliente>>ident_acao;
                if(ident_cliente < 0 || ident_acao < 0){
                    return -1; //Identificador(es) informado(s) invalido(s)
                }
                Cliente* cliente = cliente_head;
                Acao* acao = acao_head;
                while(cliente->get_identificador() != ident_cliente){
                    cliente = cliente->get_prox_cliente();
                }
                if(cliente == nullptr){
                    return -1; //Identificador informado nao corresponde a nenhum cliente do sistema
                }
                while(acao->get_identificador() != ident_acao){
                    acao = acao->get_prox_acao();
                }
                if(acao == nullptr){
                    return -1; //Identificador informado nao corresponde a nenhuma acao do catalogo
                }

                cliente->add_acao(acao->get_identificador());
            }
            else if(comando == "V"){
                int ident_cliente, ident_acao;
                cin>>ident_cliente>>ident_acao;
                if(ident_cliente < 0 || ident_acao < 0){
                    return -1; //Identificador(es) informado(s) invalido(s)
                }
                Cliente* cliente = cliente_head;
                Acao* acao = acao_head;
                while(cliente->get_identificador() != ident_cliente){
                    cliente = cliente->get_prox_cliente();
                }
                if(cliente == nullptr){
                    return -1; //Identificador informado nao corresponde a nenhum cliente do sistema
                }
                while(acao->get_identificador() != ident_acao){
                    acao = acao->get_prox_acao();
                }
                if(acao == nullptr){
                    return -1; //Identificador informado nao corresponde a nenhuma acao do catalogo
                }

                cliente->rem_acao(acao->get_identificador());
            }
        }

        if(comando == "Exit"){
            return 0;
        }
    }

    return 0; 
}