#include <iostream>
#include <fstream>
#include <random>


#define NUM_ACOES 1100
#define NUM_W 10

using namespace std;
int main(){
    ofstream saida("/home/enzo/Desktop/in_teste.txt");
    if(!saida.is_open()){
        cout<<"Nao foi possivel abrir arquivo"<<endl;
    }
    random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> distr(1, 100);
    

    int NUM_CLIENTES = 20;
    int NUM_ITERACOES = 1000;

    int INTERVALO_CONSULTAS = 300;

    saida<<"M "<<NUM_W<<" RET AVGRET STAB CONS"<<endl;
    for(int i=0; i<NUM_ACOES; i++){
        saida<<"A "<<i<<endl;
    }
    for(int i=0; i<NUM_CLIENTES; i++){
        saida<<"U "<<i<<endl;
    }
    for(int i=0; i<NUM_CLIENTES; i++){
        for(int j=0; j<NUM_ACOES; j++){
            saida<<"B "<<i<<" "<<j<<endl;
        }
    }
    for(int i=0; i<NUM_ACOES; i++){
        saida<<"P "<<i<<" "<<distr(gen)<<endl;
    }

    int num_consultas = 0;
    for(int ITER = 0; ITER <= NUM_ITERACOES; ITER++){
        saida<<"P "<<(ITER)%NUM_ACOES<<" "<<distr(gen)<<endl;
        if(!(ITER%INTERVALO_CONSULTAS)){
            for(int i=0; i<NUM_CLIENTES; i++){
                saida<<"Q "<<num_consultas<<" "<<i<<" "<<NUM_W<<" 4 RET 1 AVGRET 1 STAB 1 CONS 1"<<endl;
                num_consultas++;
            }
        }
    }

    return 0;
}