#include "acao.hpp"
#include "cliente.hpp"
//#include "consulta.hpp"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>

using namespace std;

struct item_consulta{
    float valor_parical = 0, valor_total = 0;
    Acao* acao = nullptr;
};

float Ri(Acao* acao, int i){
    return ((acao->get_preco(i))/(acao->get_preco(i-1)))-1;
}

float RET(Acao* acao, int w){ //Metricas[0]
    if(acao->get_preco(0) == 0){
        return -200;
    }
    return ((acao->get_preco(w-1)/acao->get_preco(0))-1);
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

bool set_valores_parciais(item_consulta* itens, int quant_itens, int w, std::string metrica){
    if(metrica == "RET"){
        for(int i=0; i<quant_itens; i++){
            itens[i].valor_parical+=RET(itens[i].acao, w);
        }
        return true;
    }
    else if(metrica == "AVGRET"){
        for(int i=0; i<quant_itens; i++){
            itens[i].valor_parical+=AVGRET(itens[i].acao, w);
        }
        return true;
    }
    else if(metrica == "STAB"){
        for(int i=0; i<quant_itens; i++){
            itens[i].valor_parical+=STAB(itens[i].acao, w);
        }
        return true;
    }
    else if(metrica == "CONS"){
        for(int i=0; i<quant_itens; i++){
            itens[i].valor_parical+=CONS(itens[i].acao, w);
        }
        return true;
    }
    else{
        return false; //Valor de metrica incompativel com os predefinidos
    }
}

item_consulta* merge_sort_itens(item_consulta* itens, int quant_itens){
    for(int i=0; i<quant_itens; i++){
    }
    if(quant_itens == 1){
        return itens;
    }
    
    int quant_arred = (int)ceil((float)quant_itens/2);
    
    item_consulta* vetor_esquerdo = merge_sort_itens(itens,quant_itens/2);
    item_consulta* vetor_direito = merge_sort_itens(itens+quant_itens/2, quant_arred);

    item_consulta* vetor_ordenado = new item_consulta[quant_itens];

    int ind_e = 0, ind_d = 0, k = 0;
    while(ind_e < quant_itens/2 && ind_d < quant_arred){
        if(vetor_esquerdo[ind_e].valor_parical > vetor_direito[ind_d].valor_parical){
            vetor_ordenado[k] = vetor_esquerdo[ind_e];
            ind_e++;
            k++;
        }else if(vetor_esquerdo[ind_e].valor_parical < vetor_direito[ind_d].valor_parical){
            vetor_ordenado[k] = vetor_direito[ind_d];
            ind_d++;
            k++;
        }else{
            if(vetor_esquerdo[ind_e].acao->get_identificador() < vetor_direito[ind_d].acao->get_identificador()){
                vetor_ordenado[k] = vetor_esquerdo[ind_e];
                ind_e++;
                k++;
                vetor_ordenado[k] = vetor_direito[ind_d];
                ind_d++;
                k++; 
            }
            else if(vetor_esquerdo[ind_e].acao->get_identificador() > vetor_direito[ind_d].acao->get_identificador()){
                vetor_ordenado[k] = vetor_direito[ind_d];
                ind_d++;
                k++;
                vetor_ordenado[k] = vetor_esquerdo[ind_e];
                ind_e++;
                k++;
            }
            else if(vetor_esquerdo[ind_e].acao->get_identificador() == vetor_direito[ind_d].acao->get_identificador()){
                cout<<"ELEMENTOS COMPARADOS POSSUEM O MESMO IDENTIFICADOR, DEVERIA SER IMPOSSIVEL"<<endl;
                cout<<ind_e<<" "<<vetor_esquerdo[ind_e].acao->get_identificador()<<endl;
                cout<<ind_d<<" "<<vetor_direito[ind_d].acao->get_identificador()<<endl;
                cout<<quant_itens<<endl;
                exit(-1);
            }
        }
    }
    if(ind_e == quant_itens/2){
        while(ind_d < quant_arred){
            vetor_ordenado[k] = vetor_direito[ind_d];
            ind_d++;
            k++;
        }
    }else{
        while(ind_e < quant_itens/2){
            vetor_ordenado[k] = vetor_esquerdo[ind_e];
            ind_e++;
            k++;
        }
    }

    if(quant_itens == 3){
        delete vetor_direito; //Apenas o lado direito do vetor foi criado a partir de um new
    }
    else if(quant_itens > 3){
        delete vetor_direito;
        delete vetor_esquerdo;
    }

    return vetor_ordenado;
}

bool ordenacao_global(item_consulta* itens, int quant_itens, int w, std::string* metricas, int num_metricas, float* pesos){
    for(int metr = 0; metr < num_metricas; metr++){
        if(!set_valores_parciais(itens, quant_itens, w, metricas[metr])){
            return false; //Nao foi possivel realizar algum dos itens
        }
        item_consulta* itens_ordenados_parcial = merge_sort_itens(itens, quant_itens);
        for(int i=0; i<quant_itens; i++){
            itens[i] = itens_ordenados_parcial[i];
        }

        for(int i=0; i<quant_itens; i++){
            itens[i].valor_total += (quant_itens-i)*pesos[metr];
            itens[i].valor_parical = 0;
        }
    }

    for(int i=0; i<quant_itens; i++){
        itens[i].valor_parical = itens[i].valor_total; //Transfere o valor total para o valor parcial, permitindo o funcionamento do merge sort
    }
    item_consulta* itens_ordenados_total = merge_sort_itens(itens, quant_itens);

    for(int i=0; i<quant_itens; i++){
        itens[i] = itens_ordenados_total[i];
    }
    
    return true;
}

int Acao::num_acoes = 0;
int Acao::precos_size = 0;

int main(){

    string nome_arquivo;
    cin>>nome_arquivo;

    ifstream arquivo(nome_arquivo);
    if(!arquivo.is_open()){
        cout<<"Arquivo fornecido nao encontrado"<<endl;
        return -1;
    }

    string comando;
    Acao* acao_head = nullptr;
    acao_head->set_num_acoes(0); //PROVAVELMENTE DA ERRO
    Cliente* cliente_head = nullptr;

    //int** valores_consulta;

    int w = -1;

    bool metricas[4] {false};

    bool metricas_inseridas = false;
    bool acoes_inseridas = false;
    bool clientes_inseridos = false;

    cout<<setprecision(2)<<fixed;

    while(arquivo>>comando){
        if(!metricas_inseridas){
            if(comando != "M"){
                cout<<"Outro comando foi dado antes do esperado (Esperava-se M). Comando inserido: "<<comando<<endl;
                return -1; //Alguma outra instrucao foi dada antes da insercao das metricas
            }
            arquivo>>w;
            string metr;
            while(arquivo>>metr){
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
                        cout<<"Outro comando foi dado antes do esperado (Esperava-se uma das metricas definidas). Comando inserido: "<<comando<<endl;
                        return -1; //Entrada não esperada para metr
                    }
                }
            }
        }
        if(!acoes_inseridas){
            while(comando == "A"){
                int identificador;
                arquivo>>identificador;
                if(identificador < 0){
                    cout<<"Identificador inserido invalido (Esperava-se > 0). Identificador inserido: "<<identificador<<endl;
                    return -1; //Valor identificador de acao invalido
                }

                if(acao_head == nullptr){
                    acao_head = new Acao(identificador, w);
                }else{
                    Acao* buffer = acao_head;
                    while(buffer->get_prox_acao() != nullptr){
                        if(buffer->get_identificador() == identificador){
                            cout<<"Identificador inserido ja usado por outra acao."<<endl;
                            return -1; //Valor identificador ja existente para outra acao
                        }
                        buffer = buffer->get_prox_acao();
                    }
                    if(buffer->get_identificador() == identificador){
                        cout<<"Identificador inserido ja usado por outra acao."<<endl;
                        return -1; //Valor identificador ja existente para outra acao
                    }
                    buffer->set_prox_acao(new Acao(identificador, w)); 
                }
                arquivo>>comando;
            }  
            acoes_inseridas = true;
            if(comando != "U"){
                cout<<"Outro comando foi dado antes do esperado (Esperava-se U). Comando inserido: "<<comando<<endl;
                return -1; //Alguma outra instrucao foi dada apos a insercao das acoes
            }
        }
        if(!clientes_inseridos){
            while(comando == "U"){
                int identificador;
                arquivo>>identificador;
                if(identificador < 0){
                    cout<<"Identificador inserido invalido (Esperava-se > 0). Identificador inserido: "<<identificador<<endl;
                    return -1; //Valor identificador de acao invalido
                }

                if(cliente_head == nullptr){
                    cliente_head = new Cliente(identificador);
                }else{
                    Cliente* buffer = cliente_head;
                    while(buffer->get_prox_cliente() != nullptr){
                        if(buffer->get_identificador() == identificador){
                            cout<<"Identificador inserido ja usado por outro cliente."<<endl;
                            return -1; //Valor identificador ja existente para outro cliente
                        }
                        buffer = buffer->get_prox_cliente();
                    }
                    if(buffer->get_identificador() == identificador){
                        cout<<"Identificador inserido ja usado por outro cliente."<<endl;
                        return -1; //Valor identificador ja existente para outro cliente
                    }
                    buffer->set_prox_cliente(new Cliente(identificador)); 
                }
                arquivo>>comando;
            }  
            clientes_inseridos = true;
        }
        if(metricas_inseridas && acoes_inseridas && clientes_inseridos){
            if(comando == "M" || comando == "A" || comando == "U"){
                cout<<"Outro comando foi dado após o esperado (Esperava-se P, B, V ou Q). Comando inserido: "<<comando<<endl;
                return -1; //Entrada de comando invalido; Metricas, Acoes e Clientes todos ja inseridos
            }
            else if(comando == "P"){
                int identificador;
                float preco;
                arquivo>>identificador>>preco;
                if(identificador < 0 || preco < 0){
                    return -1; //Valor(es) informado(s) invalido(s)
                }
                Acao* buffer = acao_head;
                while(buffer->get_identificador() != identificador && buffer->get_prox_acao() != nullptr){
                    buffer = buffer->get_prox_acao();
                }
                if(buffer == nullptr){
                    cout<<"Identificador inserido nao corresponde a nenhuma acao cadastrada. Identificador inserido: "<<identificador<<endl;
                    return -1; //Identificador informado nao corresponde a nenhuma acao do catalogo
                }
                else{
                    buffer->cotacao(preco);
                }
            }
            else if(comando == "B"){
                int ident_cliente, ident_acao;
                arquivo>>ident_cliente>>ident_acao;
                if(ident_cliente < 0 || ident_acao < 0){
                    return -1; //Identificador(es) informado(s) invalido(s)
                }
                Cliente* cliente = cliente_head;
                Acao* acao = acao_head;
                while(cliente->get_identificador() != ident_cliente && cliente->get_prox_cliente() != nullptr){
                    cliente = cliente->get_prox_cliente();
                }
                if(cliente == nullptr){
                    return -1; //Identificador informado nao corresponde a nenhum cliente do sistema
                }
                while(acao->get_identificador() != ident_acao && acao->get_prox_acao() != nullptr){
                    acao = acao->get_prox_acao();
                }
                if(acao == nullptr){
                    return -1; //Identificador informado nao corresponde a nenhuma acao do catalogo
                }

                cliente->add_acao(acao->get_identificador());
            }
            else if(comando == "V"){
                int ident_cliente, ident_acao;
                arquivo>>ident_cliente>>ident_acao;
                if(ident_cliente < 0 || ident_acao < 0){
                    return -1; //Identificador(es) informado(s) invalido(s)
                }
                Cliente* cliente = cliente_head;
                Acao* acao = acao_head;
                while(cliente->get_identificador() != ident_cliente && cliente->get_prox_cliente() != nullptr){
                    cliente = cliente->get_prox_cliente();
                }
                if(cliente == nullptr){
                    return -1; //Identificador informado nao corresponde a nenhum cliente do sistema
                }
                while(acao->get_identificador() != ident_acao && acao->get_prox_acao() != nullptr){
                    acao = acao->get_prox_acao();
                }
                if(acao == nullptr){
                    return -1; //Identificador informado nao corresponde a nenhuma acao do catalogo
                }

                cliente->rem_acao(acao->get_identificador());
            }
            else if(comando == "Q"){
                int id_consulta, id_cliente, n, num_metricas;
                arquivo>>id_consulta>>id_cliente>>n>>num_metricas;
                string metricas[num_metricas];
                float pesos[num_metricas];
                for(int i=0; i<num_metricas; i++){ //Lembrar de fazer verificacao se metricas estao de acordo com previamente informado
                    arquivo>>metricas[i];
                    arquivo>>pesos[i];
                }
                item_consulta itens[acao_head->get_num_acoes()];
                Acao* buffer_acao = acao_head;
                for(int i=0; i<acao_head->get_num_acoes(); i++){
                    itens[i].acao = buffer_acao;
                    buffer_acao = buffer_acao->get_prox_acao();
                }
                if(!ordenacao_global(itens, acao_head->get_num_acoes(), w, metricas, num_metricas, pesos)){
                    return -1; //Houve algum erro ao realizar a ordenacao global das acoes
                }

                Cliente* cliente_especificado = cliente_head;
                while(cliente_especificado->get_identificador() != id_cliente && cliente_especificado->get_prox_cliente() != nullptr){
                    cliente_especificado = cliente_especificado->get_prox_cliente();
                }
                if(cliente_especificado == nullptr){
                    return -1; //ID de cliente informado nao corresponde a nenhum cliente cadastrado
                }

                int indice_itens_cliente[cliente_especificado->get_num_acoes()];
                int iterador_indice_itens_cliente = 0;
                for(int i=0; i<acao_head->get_num_acoes(); i++){
                    for(int z = 0; z < cliente_especificado->get_size_vet_acoes(); z++){
                        if(itens[i].acao->get_identificador() == cliente_especificado->get_acoes()[z]){
                            indice_itens_cliente[iterador_indice_itens_cliente] = i;
                            iterador_indice_itens_cliente++;
                            break;
                        }
                    }
                }

                if(n > cliente_especificado->get_num_acoes()){
                    for(int j=0; j<cliente_especificado->get_num_acoes(); j++){
                        cout<<"R "<<id_consulta<<" M "<<j<<" "<<itens[indice_itens_cliente[j]].acao->get_identificador()<<" "<<itens[indice_itens_cliente[j]].valor_parical<<endl;
                    }
                    for(int j=0; j<cliente_especificado->get_num_acoes(); j++){
                        cout<<"R "<<id_consulta<<" P "<<j<<" "<<itens[indice_itens_cliente[cliente_especificado->get_num_acoes()-(j+1)]].acao->get_identificador()<<" "<<itens[indice_itens_cliente[cliente_especificado->get_num_acoes()-(j+1)]].valor_parical<<endl;
                    }
                }
                else{
                    for(int j=0; j<n; j++){
                        cout<<"R "<<id_consulta<<" M "<<j<<" "<<itens[indice_itens_cliente[j]].acao->get_identificador()<<" "<<itens[indice_itens_cliente[j]].valor_parical<<endl;
                    }
                    for(int j=0; j<n; j++){
                        cout<<"R "<<id_consulta<<" P "<<j<<" "<<itens[indice_itens_cliente[cliente_especificado->get_num_acoes()-(j+1)]].acao->get_identificador()<<" "<<itens[indice_itens_cliente[cliente_especificado->get_num_acoes()-(j+1)]].valor_parical<<endl;
                    }
                    
                }
                
            }
            else{
                cout<<"Comando invalido. Possiveis comandos: P, B, V, Q."<<endl;
            }
        }
    }

    return 0; 
}