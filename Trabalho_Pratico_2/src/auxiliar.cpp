#include "auxiliar.hpp"

void quick_sort(int* vetor_inicial, int tamanho_vetor){
    std::cout<<"Chamou a funcao mais uma vez"<<std::endl;
    if(tamanho_vetor <= 1){
        return;
    }

    int pivo = vetor_inicial[tamanho_vetor/2];
    int indice_esquerdo=0, indice_direito=tamanho_vetor-1;

    while(indice_direito >= indice_esquerdo){
        while(vetor_inicial[indice_esquerdo] < pivo){
            indice_esquerdo++;
        }
        while(vetor_inicial[indice_direito] > pivo){
            indice_direito--;
        }
        if(indice_direito < indice_esquerdo){
            break;
        }
        int temp = vetor_inicial[indice_esquerdo];
        vetor_inicial[indice_esquerdo] = vetor_inicial[indice_direito];
        vetor_inicial[indice_direito] = temp;
        indice_direito--;
        indice_esquerdo++;
    }

    quick_sort(vetor_inicial, indice_direito + 1);
    if(indice_esquerdo < tamanho_vetor){
        quick_sort(&vetor_inicial[indice_esquerdo], tamanho_vetor-indice_esquerdo);
    }
}