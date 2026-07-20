#include <iostream>
#include <fstream>
#include <random>
#include <sstream>
#include <cmath>


#define TOTAL_LINHAS 100

#define NUM_USUARIOS 10
#define NUM_PRODUTOS 10

#define CHANCE_PESQUISA 20
#define CHANCE_US_PROD 50

using namespace std;

void fazer_string(int numero, stringstream& palavra){
    if(numero == 0){
        palavra<<(char)(65);
        return;
    }
    if(numero < 27){//E UMA LETRA SO
        palavra<<(char)(numero+64);
        return;
    }
    int comparador = 26*26 + 26;
    int letras = 2;
    while(numero > comparador){
        letras++;
        comparador += pow(26, letras);
    }

    int potencia = (int)pow(26, letras-1);
    int letra = (numero / potencia);
    
    if((numero-letra*potencia) < (int)pow(26, letras-2)){
        letra--;
    }
    else if((numero-letra*potencia) == 26){
        letra--;
    }

    palavra<<(char)(letra+64);
    numero -= letra*potencia;
    fazer_string(numero, palavra);
}



int main(){
    stringstream palavra;
    string s_palavra;
    palavra>>s_palavra;

    random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> distr_100(0, 100);
    std::uniform_int_distribution<> num_entidades(1, TOTAL_LINHAS);

    std::uniform_int_distribution<> num_parametros(1, 3);

    ofstream saida;
    saida.open("/home/enzo/Desktop/input_tp3.txt");

    int total_usuarios = -1;
    int total_produtos = -1;
    int total_compras = -1;
    int total_reposicoes = -1;

    for(int i=1; i<= TOTAL_LINHAS; i++){
        if(distr_100(gen) < CHANCE_PESQUISA){//VAI FAZER UMA PESQUISA
            int num_gerado = distr_100(gen);
            if(num_gerado < 25){//LU
                if(total_usuarios == -1){
                    i--;
                    continue;
                }
                saida<<"LU";
                for(int k=0; k<(int)num_parametros(gen); k++){
                    int param_usado = distr_100(gen);
                    if(param_usado < 16){//BUSCAR POR ID
                        int id = num_entidades(gen);
                        while(id > total_usuarios){
                            id = num_entidades(gen);
                        }
                        saida<<" id "<<id;
                    }
                    else if(param_usado < 32){//BUSCAR POR NOME
                        int nome = distr_100(gen);
                        palavra.str("");
                        palavra.clear();
                        s_palavra="";
                        fazer_string(nome, palavra);
                        palavra>>s_palavra;
                        saida<<" nome "<<s_palavra;
                    }   
                    else if (param_usado < 48){//BUSCAR POR IDADE
                        int idade = num_entidades(gen);
                        saida<<" idade "<<idade;
                    }
                    else if (param_usado < 64){//BUSCAR POR CIDADE
                        int nome = distr_100(gen);
                        palavra.str("");
                        palavra.clear();
                        s_palavra="";
                        fazer_string(nome, palavra);
                        palavra>>s_palavra;
                        saida<<" cidade "<<s_palavra;
                    }
                    else if(param_usado < 80){//BUSCAR POR ESTADO
                        int nome = distr_100(gen);
                        palavra.str("");
                        palavra.clear();
                        s_palavra="";
                        fazer_string(nome, palavra);
                        palavra>>s_palavra;
                        saida<<" estado "<<s_palavra;
                    }
                    else{//BUSCAR POR NACIONALIDADE
                        int nome = distr_100(gen);
                        palavra.str("");
                        palavra.clear();
                        s_palavra="";
                        fazer_string(nome, palavra);
                        palavra>>s_palavra;
                        saida<<" nacionalidade "<<s_palavra;
                    }
                }
                saida<<endl;
            }
            else if(num_gerado < 50){//LP
                if(total_produtos == -1){
                    i--;
                    continue;
                }
                saida<<"LP";
                for(int k=0; k<(int)num_parametros(gen); k++){
                    int param_usado = distr_100(gen);
                    if(param_usado < 20){//BUSCAR POR ID
                        int id = num_entidades(gen);
                        while(id > total_produtos){
                            id = num_entidades(gen);
                        }
                        saida<<" id "<<id;
                    }
                    else if(param_usado < 40){//BUSCAR POR NOME
                        int nome = distr_100(gen);
                        palavra.str("");
                        palavra.clear();
                        s_palavra="";
                        fazer_string(nome, palavra);
                        palavra>>s_palavra;
                        saida<<" nome "<<s_palavra;
                    }
                    else if (param_usado < 60){//BUSCAR POR CATEGORIA
                        int nome = distr_100(gen);
                        palavra.str("");
                        palavra.clear();
                        s_palavra="";
                        fazer_string(nome, palavra);
                        palavra>>s_palavra;
                        saida<<" categoria "<<s_palavra;
                    }
                    else if (param_usado < 80){//BUSCAR POR MARCA
                        int nome = distr_100(gen);
                        palavra.str("");
                        palavra.clear();
                        s_palavra="";
                        fazer_string(nome, palavra);
                        palavra>>s_palavra;
                        saida<<" marca "<<s_palavra;
                    }
                    else{//BUSCAR POR CONDIÇÃO
                        int nome = distr_100(gen);
                        palavra.str("");
                        palavra.clear();
                        s_palavra="";
                        fazer_string(nome, palavra);
                        palavra>>s_palavra;
                        saida<<" condicao "<<s_palavra;
                    }
                }
                saida<<endl;
            }
            else if(num_gerado < 75){//LC
                if(total_usuarios == -1){
                    i--;
                    continue;
                }
                if(total_produtos == -1){
                    i--;
                    continue;
                }
                if(total_compras == -1){
                    i--;
                    continue;
                }
                saida<<"LC";
                for(int k=0; k<(int)num_parametros(gen); k++){
                    int param_usado = distr_100(gen);
                    if(param_usado < 25){//BUSCAR POR ID
                        int id = num_entidades(gen);
                        while(id > total_compras){
                            id = num_entidades(gen);
                        }
                        saida<<" id "<<id;
                    }
                    else if(param_usado < 50){//BUSCAR POR TIMESTAMP
                        int timestamp = distr_100(gen);
                        saida<<" timestamp "<<timestamp;
                    }
                    else if (param_usado < 75){//BUSCAR POR ID_USUARIO
                        int id_usuario = num_entidades(gen);
                        while(id_usuario > total_usuarios){
                            id_usuario = num_entidades(gen);
                        }
                        saida<<" id_usuario "<<id_usuario;
                    }
                    else{//BUSCAR POR ID_PRODUTO
                        int id_produto = num_entidades(gen);
                        while(id_produto > total_compras){
                            id_produto = num_entidades(gen);
                        }
                        saida<<" id_produto "<<id_produto;
                    }
                }
                saida<<endl;
            }
            else{//LR
                if(total_produtos == -1){
                    i--;
                    continue;
                }
                if(total_reposicoes == -1){
                    i--;
                    continue;
                }
                saida<<"LR";
                for(int k=0; k<(int)num_parametros(gen); k++){
                    int param_usado = distr_100(gen);
                    if(param_usado < 33){//BUSCAR POR ID
                        int id = num_entidades(gen);
                        while(id > total_reposicoes){
                            id = num_entidades(gen);
                        }
                        saida<<" id "<<id;
                    }
                    else if(param_usado < 66){//BUSCAR POR TIMESTAMP
                        int timestamp = distr_100(gen);
                        saida<<" timestamp "<<timestamp;
                    }
                    else{//BUSCAR POR ID_PRODUTO
                        int id_produto = num_entidades(gen);
                        while(id_produto > total_compras){
                            id_produto = num_entidades(gen);
                        }
                        saida<<" id_produto "<<id_produto;
                    }
                }
                saida<<endl;
            }
        }
        else{//VAI FAZER UMA INSERCAO
            if(distr_100(gen) < CHANCE_US_PROD){//VAI INSERIR UM USUARIO OU PRODUTO
                if(distr_100(gen) < 50){//USUARIO
                    int nome = distr_100(gen);
                        palavra.str("");
                        palavra.clear();
                        s_palavra="";
                        fazer_string(nome, palavra);
                        palavra>>s_palavra;
                    saida<<"U "<<s_palavra<<" "<<distr_100(gen);
                    for(int k=0; k<3; k++){
                        int nome = distr_100(gen);
                        palavra.str("");
                        palavra.clear();
                        s_palavra="";
                        fazer_string(nome, palavra);
                        palavra>>s_palavra;
                        saida<<" "<<s_palavra;
                    }
                    total_usuarios++;
                    saida<<endl;
                }
                else{//PRODUTO
                    int nome = distr_100(gen);
                    palavra.str("");
                    palavra.clear();
                    s_palavra="";
                    fazer_string(nome, palavra);
                    palavra>>s_palavra;
                    saida<<"P "<<s_palavra<<" 200 "<<distr_100(gen) + 1;
                    for(int k=0; k<3; k++){
                        int nome = distr_100(gen);
                        palavra.str("");
                        palavra.clear();
                        s_palavra="";
                        fazer_string(nome, palavra);
                        palavra>>s_palavra;
                        saida<<" "<<s_palavra;
                    }
                    total_produtos++;
                    saida<<endl;
                }
            }
            else{//VAI INSERIR UMA COMPRA OU REPOSICAO
                if(distr_100(gen) < 50){//COMPRA
                    if(total_usuarios == -1){
                        i--;
                        continue;
                    }
                    if(total_produtos == -1){
                        i--;
                        continue;
                    }
                    saida<<"C "<<distr_100(gen)<<" ";
                    int a_inserir = num_entidades(gen);
                    while(a_inserir > total_usuarios){
                        a_inserir = num_entidades(gen);
                    }
                    saida<<a_inserir;
                    while(a_inserir > total_produtos){
                        a_inserir = num_entidades(gen);
                    }
                    int insercoes = a_inserir;
                    for(int k=0; k<insercoes; k++){
                        while(a_inserir > total_produtos){
                            a_inserir = num_entidades(gen);
                        }
                        saida<<" "<<a_inserir<<" "<<distr_100(gen) + 1;
                    }
                    saida<<endl;
                    total_compras++;
                }
                else{//REPOSICAO
                    if(total_produtos == -1){
                        i--;
                        continue;
                    }
                    saida<<"R "<<distr_100(gen);
                    int a_inserir = num_entidades(gen);
                    while(a_inserir > total_produtos){
                        a_inserir = num_entidades(gen);
                    }
                    int insercoes = a_inserir;
                    for(int k=0; k<insercoes; k++){
                        while(a_inserir > total_produtos){
                            a_inserir = num_entidades(gen);
                        }
                        saida<<" "<<a_inserir<<" "<<distr_100(gen) + 1;
                    }
                    saida<<endl;
                    total_reposicoes++;
                }
            }
        }
        
    }
    return 0;
}