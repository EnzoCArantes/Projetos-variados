#include <iostream>

using namespace std;

#define OUTPUT_FILE_FLAG 0

#define NUM_LINHAS 3
#define NUM_COLUNAS 3
#define PESO_ARESTAS 1

#define NUM_AMIGOS 5

int main(){

    if(OUTPUT_FILE_FLAG){
        FILE *output;
        output = fopen("nome_arquivo.txt", "w");

        fprintf(output, "%i %i %i\n", NUM_COLUNAS*NUM_LINHAS, (2*NUM_COLUNAS*NUM_LINHAS) - (NUM_COLUNAS + NUM_LINHAS), NUM_AMIGOS);
        for(int z=0; z<NUM_LINHAS; z++){
            for(int i=1; i<NUM_COLUNAS; i++){
                fprintf(output, "%i %i %i\n", (z*NUM_COLUNAS)+i, (z*NUM_COLUNAS)+i+1, PESO_ARESTAS);
            }//IMPRIME AS LINHAS DO RETANGULO
            if(z < NUM_LINHAS-1){
                for(int i=1; i<=NUM_COLUNAS; i++){
                    fprintf(output, "%i %i %i\n", (z*NUM_COLUNAS)+i, ((z+1)*NUM_COLUNAS)+i, PESO_ARESTAS);
                }//IMPRIME AS COLUNAS DO RETANGULO
            }
        }
    }
    else{
        printf("%i %i %i\n", NUM_COLUNAS*NUM_LINHAS, (2*NUM_COLUNAS*NUM_LINHAS) - (NUM_COLUNAS + NUM_LINHAS), NUM_AMIGOS);
        for(int z=0; z<NUM_LINHAS; z++){
            for(int i=1; i<NUM_COLUNAS; i++){
                printf("%i %i %i\n", (z*NUM_COLUNAS)+i, (z*NUM_COLUNAS)+i+1, PESO_ARESTAS);
            }//IMPRIME AS LINHAS DO RETANGULO
            if(z < NUM_LINHAS-1){
                for(int i=1; i<=NUM_COLUNAS; i++){
                    printf("%i %i %i\n", (z*NUM_COLUNAS)+i, ((z+1)*NUM_COLUNAS)+i, PESO_ARESTAS);
                }//IMPRIME AS COLUNAS DO RETANGULO
            }
        }
    }

    return 0;
}