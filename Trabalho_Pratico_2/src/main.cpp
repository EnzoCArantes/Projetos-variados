#include <iostream>


#include "dicionario.hpp"
#include "entidade.hpp"
#include "grafo.hpp"
#include "tema.hpp"
#include "usuario.hpp"

using namespace std;
int main(){
    string comando;
    Dicionario dicionario_temas;
    Dicionario dicionario_social;

    Grafo grafo_temas('M', &dicionario_temas);
    Grafo grafo_social('M', &dicionario_social);

    while(cin>>comando){
        if(comando == "A"){
            char modo;
            cin>>modo;
            if(modo != 'M' && modo != 'L'){
                cout<<"ERRO: ENTRADA INESPERADA: "<<modo<<" (ESPERAVA-SE 'M' OU 'S')"<<endl;
                continue;
            }
            else{
                grafo_temas.mudar_representacao(modo);
                grafo_social.mudar_representacao(modo);
            }
        }
        else if(comando == "T"){
            string nome;
            char tipo;
            cin>>nome>>tipo;
            Tema* novo_tema = new Tema(nome, tipo);
            dicionario_temas.add_tema(novo_tema, grafo_temas.add_entidade(novo_tema->get_identificador(), 'T'));
        }
    }

    return 0;
}