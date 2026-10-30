#include <iostream>

int calcular_matriz(int** matriz, const int& max_saltos_longos, const int& num_pedras, int* apoios, int indice_atual, int longos_consecutivos, const int& salto_curto, const int& salto_longo){
    

    if(indice_atual == num_pedras){ // Cheguei no outro lado do rio

        //IMPRESSAO TESTE
        std::cout<<"Verificando apoio em indice "<<indice_atual<<", saltos longos consecutivos "<<longos_consecutivos<<std::endl;
    
        std::cout<<"ANTES"<<std::endl;
        for(int i=0; i<=num_pedras; i++){
            for(int z=0; z<=max_saltos_longos; z++){
                std::cout<<matriz[i][z]<<" ; ";
            }
            printf("\n");
        }
        
        matriz[indice_atual][longos_consecutivos] = 0;

        std::cout<<std::endl<<std::endl<<"DEPOIS"<<std::endl;

        for(int i=0; i<=num_pedras; i++){
            for(int z=0; z<=max_saltos_longos; z++){
                std::cout<<matriz[i][z]<<" ; ";
            }
            printf("\n");
        }
        std::cout<<"~~~~~~~~~~~~~~"<<std::endl;
        return 0;
    }

    int menor_ja_encontrado = -1;
    for(int i=1; i<=(num_pedras-indice_atual); i++){
        int menor_iteracao = -1;

        if(apoios[indice_atual+i] <= (apoios[indice_atual]+salto_curto)){ // Alcanco com um salto curto
            menor_iteracao = calcular_matriz(matriz, max_saltos_longos, num_pedras, apoios, indice_atual+i, 0, salto_curto, salto_longo) + 1;
        }
        else if((longos_consecutivos < max_saltos_longos) && (apoios[indice_atual+i] <= (apoios[indice_atual]+salto_longo))){ // Consigo e posso alcancar com salto longo
            menor_iteracao = calcular_matriz(matriz, max_saltos_longos, num_pedras, apoios, indice_atual+i, longos_consecutivos+1, salto_curto, salto_longo) + 1;
        }
        else{ // Nao alcanco de forma nenhuma
            break;
        }

        if(menor_iteracao == 0){ // Continue. Imagine um cenario em que eu so posso dar mais um salto longo que alcanca diversas pedras, mas um salto curto a partir da primeira nao alcanca outra;
                                // Nesse cenario, essa pedra retornaria -1 (pois nao consegue alcancar ninguem), mas ainda ha esperanca nas seguintes pedras.
            continue;
        }
        if(menor_ja_encontrado == -1){ // Primeiro menor numero de saltos ja encontrado
            menor_ja_encontrado = menor_iteracao;
            continue;
        }

        if(menor_iteracao < menor_ja_encontrado){ // Ja havia encontrado um menor numero de saltos, mas essa iteracao retornou um menor ainda
            menor_ja_encontrado = menor_iteracao;
        }
    }

    //IMPRESSAO TESTE
    std::cout<<"Verificando apoio em indice "<<indice_atual<<", saltos longos consecutivos "<<longos_consecutivos<<std::endl;
    
    std::cout<<"ANTES"<<std::endl;
    for(int i=0; i<=num_pedras; i++){
        for(int z=0; z<=max_saltos_longos; z++){
            std::cout<<matriz[i][z]<<" ; ";
        }
        printf("\n");
    }

    matriz[indice_atual][longos_consecutivos] = menor_ja_encontrado;

    std::cout<<std::endl<<std::endl<<"DEPOIS"<<std::endl;

    for(int i=0; i<=num_pedras; i++){
        for(int z=0; z<=max_saltos_longos; z++){
            std::cout<<matriz[i][z]<<" ; ";
        }
        printf("\n");
    }
    std::cout<<"~~~~~~~~~~~~~~"<<std::endl;
    return menor_ja_encontrado;
}

using namespace std;

int main(){
    int num_pedras = 0, dist_margem = 0, max_saltos_longos = 0;
    scanf("%i %i %i", &num_pedras, &dist_margem, &max_saltos_longos);

    int salto_curto = 0, salto_longo = 0;
    if(num_pedras == 0){ // No rio ha somente suas duas margens
        scanf("%i %i", &salto_curto, &salto_longo);
        if(dist_margem <= salto_longo){ //Consigo alcancar a outra margem com um unico salto longo
            printf("%i", 1);
        }
        else{
            printf("%i", -1);
        }
        return 0;
    }

    //Configuracao do vetor de distancias

    int apoios[num_pedras+1];
    for(int i=0; i<num_pedras; i++){
        scanf("%i", apoios+i);
    }
    apoios[num_pedras] = dist_margem; 


    scanf("%i %i", &salto_curto, &salto_longo);


    //Configuracao da matriz de numero minimo de saltos ate o fim

    int* matriz[num_pedras+1];
    for(int i=0; i<=num_pedras; i++){
        int* buffer = new int[max_saltos_longos+1];
        for(int z=0; z<=max_saltos_longos; z++){
            buffer[z]=-1;
        }
        matriz[i]=buffer;
    }


    //IMPRESSAO TESTE
    for(int i=0; i<=num_pedras; i++){
        for(int z=0; z<=max_saltos_longos; z++){
            cout<<matriz[i][z]<<" ; ";
        }
        printf("\n");
    }


    int menor_num_saltos;

    if(apoios[0] <= salto_curto+1){ //Alcanco a primeira pedra a partir da margem inicial. +1 pois a margem inicial se encontra na posicao 1.
        menor_num_saltos = calcular_matriz(matriz, max_saltos_longos, num_pedras, apoios, 0, 0, salto_curto, salto_longo);
    }
    else if(apoios[0] <= salto_longo+1){ //Alcanco a primeira pedra a partir da margem inicial SOMENTE com um salto longo.
        menor_num_saltos = calcular_matriz(matriz, max_saltos_longos, num_pedras, apoios, 0, 1, salto_curto, salto_longo);
    }
    else{ //Nem sequer consigo alcancar a primeira pedra do rio.
        printf("%i\n", -1);
        return 0;
    }

    //IMPRESSAO TESTE
    cout<<"==============="<<endl;

    for(int i=0; i<=num_pedras; i++){
        for(int z=0; z<=max_saltos_longos; z++){
            std::cout<<matriz[i][z]<<" ; ";
        }
        printf("\n");
    }
    cout<<"~~~~~~~~~~~~~~"<<endl;

    if(menor_num_saltos == -1){
        printf("%i\n", menor_num_saltos);
    }
    else{
        printf("%i\n", menor_num_saltos+1); //+1 pois e necessario alcancar a primeira pedra do rio.
    }

    return 0;
}