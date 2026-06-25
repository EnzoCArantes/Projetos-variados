#include <iostream>
#include <fstream>
#include <random>

#define FATOR_CONSULTA 50
#define FATOR_ATUALIZACAO 50

#define FATOR_SEGUIMENTO 50
#define FATOR_REMOCAO 50

#define NUM_LINHAS 1000000
#define NUM_USUARIOS 100
#define NUM_TEMAS 100

#define REPRESENTACAO_MATRICIAL true

using namespace std;
int main(){
    ofstream saida("/home/enzo/Desktop/entrada_linhas_9!.txt");

    random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> distr(1, FATOR_CONSULTA+FATOR_ATUALIZACAO);
    std::uniform_int_distribution<> quant_temas_a_seguir(0, NUM_TEMAS);

    std::uniform_int_distribution<> escolha_temas(0, NUM_TEMAS-1);
    std::uniform_int_distribution<> escolha_usuarios(0, NUM_USUARIOS-1);

    std::uniform_int_distribution<> escolha_consulta(0, 6);
    std::uniform_int_distribution<> escolha_atualizacao(1, FATOR_SEGUIMENTO + FATOR_REMOCAO);

    float fator_consulta = (float)FATOR_CONSULTA/(FATOR_CONSULTA + FATOR_ATUALIZACAO), fator_atualizacao = (float)FATOR_ATUALIZACAO/(FATOR_CONSULTA + FATOR_ATUALIZACAO);

    cout<<"Porcentagem de consultas: "<<fator_consulta<<endl;
    cout<<"Porcentagem de atualizações: "<<fator_atualizacao<<endl;

    saida<<"Consultas - "<<fator_consulta*100<<"%"<<endl;
    saida<<"Atualizacoes - "<<fator_atualizacao*100<<"%"<<endl;
    saida<<NUM_LINHAS<<" linhas"<<endl;
    saida<<NUM_USUARIOS<<" usuarios + "<<NUM_TEMAS<<" temas = "<<NUM_USUARIOS + NUM_TEMAS<<" entidades"<<endl;

    saida<<"======================================="<<endl;

    saida<<endl<<endl<<endl;

    saida<<"arquivo"<<endl;
    saida<<"tempo"<<endl;

    if(REPRESENTACAO_MATRICIAL){
        saida<<"A M"<<endl;
    }
    else{
        saida<<"A L"<<endl;
    }
    
    for(int i=0; i<NUM_TEMAS; i++){
        saida<<"T Tema"<<i<<" Ex"<<endl;
    }
    for(int i=0; i<NUM_USUARIOS; i++){
        saida<<"U Usuario"<<i;
        for(int k=0; k<quant_temas_a_seguir(gen); k++){
            saida<<" "<<escolha_temas(gen);
        }
        saida<<endl;
    }

    // for(int i=0; i<NUM_USUARIOS; i++){
    //     for(int z=0; z<NUM_USUARIOS; z++){
    //         if(i == z){
    //             continue;
    //         }
    //         saida<<"S "<<i<<" "<<z<<endl;
    //     }
    // }



    for(int i=0; i<NUM_LINHAS; i++){
        int valor_chance = distr(gen);
        if(valor_chance<=FATOR_CONSULTA){
            int consulta = escolha_consulta(gen);
            switch (consulta){
                case 0: saida<<"LT "<<escolha_usuarios(gen)<<endl;
                    break;
                case 1: saida<<"LC "<<escolha_usuarios(gen)<<endl;
                    break;
                case 2: saida<<"LS "<<escolha_usuarios(gen)<<endl;
                    break;
                case 3: saida<<"LA "<<escolha_usuarios(gen)<<endl;
                    break;
                case 4: saida<<"Q "<<escolha_usuarios(gen)<<" "<<escolha_usuarios(gen)<<endl;
                    break;
                case 5: saida<<"G "<<escolha_usuarios(gen)<<" "<<escolha_temas(gen)<<endl;
                    break;
                case 6: saida<<"F "<<escolha_temas(gen)<<endl;
                    break;
            }
        }
        else{
            if(escolha_atualizacao(gen) < FATOR_SEGUIMENTO){
                int usuario1 = escolha_usuarios(gen), usuario2 = escolha_usuarios(gen);
                while(usuario1 == usuario2){
                    usuario2 = escolha_usuarios(gen);
                }
                saida<<"S "<<usuario1<<" "<<usuario2<<endl;
            }
            else{
                int usuario1 = escolha_usuarios(gen), usuario2 = escolha_usuarios(gen);
                while(usuario1 == usuario2){
                    usuario2 = escolha_usuarios(gen);
                }
                saida<<"R "<<usuario1<<" "<<usuario2<<endl;
            }
        }
    }
    saida<<"quit"<<endl;

    return 0;
}