#include "acao.h"
#include "cliente.h"
#include "consulta.h"

#include <iostream>
#include <iomanip>

using namespace std;


int main(){
    string comando;
    Acao* acao_head = nullptr;
    acao_head->set_num_acoes(0); //PROVAVELMENTE DA ERRO
    Cliente* cliente_head = nullptr;

    int** valores_consulta;

    int w = -1;

    bool metricas[4] {false};

    bool metricas_inseridas = false;
    bool acoes_inseridas = false;
    bool clientes_inseridos = false;

    cout<<setprecision(3);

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
            else if(comando == "Q"){
                int id_consulta, id_cliente, n, num_metricas;
                cin>>id_consulta>>id_cliente>>n>>num_metricas;
                string metricas[num_metricas];
                float pesos[num_metricas];
                for(int i=0; i<num_metricas; i++){ //Lembrar de fazer verificacao se metricas estao de acordo com previamente informado
                    cin>>metricas[i];
                    cin>>pesos[i];
                }
                item_consulta itens[acao_head->get_num_acoes()];
                if(!ordenacao_global(itens, acao_head->get_num_acoes(), w, metricas, num_metricas, pesos)){
                    return -1; //Houve algum erro ao realizar a ordenacao global das acoes
                }

                Cliente* buffer = cliente_head;
                while(buffer->get_identificador() != id_cliente && buffer->get_prox_cliente() != nullptr){
                    buffer = buffer->get_prox_cliente();
                }
                if(buffer == nullptr){
                    return -1; //ID de cliente informado nao corresponde a nenhum cliente cadastrado
                }

                int indice_itens_cliente[buffer->get_num_acoes()];
                int size_indice_itens_cliente = 0;
                for(int i=0; i<acao_head->get_num_acoes(); i++){
                    for(int z = 0; z < buffer->get_num_acoes(); z++){
                        if(itens[i].acao->get_identificador() == buffer->get_acoes()[z]){
                            indice_itens_cliente[size_indice_itens_cliente] = i;
                            size_indice_itens_cliente++;
                            break;
                        }
                    }
                }

                

                if(n > acao_head->get_num_acoes()){
                    for(int j=0; j<acao_head->get_num_acoes(); j++){
                        cout<<"R "<<id_consulta<<" M "<<j<<" "<<itens[indice_itens_cliente[j]].acao->get_identificador()<<" "<<itens[indice_itens_cliente[j]].valor_parical<<endl;
                    }
                    for(int j=0; j<acao_head->get_num_acoes(); j++){
                        cout<<"R "<<id_consulta<<" P "<<j<<" "<<itens[indice_itens_cliente[acao_head->get_num_acoes()-(j+1)]].acao->get_identificador()<<" "<<itens[indice_itens_cliente[acao_head->get_num_acoes()-(j+1)]].valor_parical<<endl;
                    }
                }
                else{
                    for(int j=0; j<n; j++){
                        cout<<"R "<<id_consulta<<" M "<<j<<" "<<itens[indice_itens_cliente[j]].acao->get_identificador()<<" "<<itens[indice_itens_cliente[j]].valor_parical<<endl;
                    }
                    for(int j=0; j<n; j++){
                        cout<<"R "<<id_consulta<<" P "<<j<<" "<<itens[indice_itens_cliente[n-(j+1)]].acao->get_identificador()<<" "<<itens[indice_itens_cliente[n-(j+1)]].valor_parical<<endl;
                    }
                }
                
            }
        }

        if(comando == "Exit"){
            return 0;
        }
    }

    return 0; 
}