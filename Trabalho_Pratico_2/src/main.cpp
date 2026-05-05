#include <iostream>


#include "dicionario.hpp"
#include "entidade.hpp"
#include "grafo.hpp"
#include "tema.hpp"
#include "usuario.hpp"

using namespace std;
int main(){
    string comando;
    Dicionario dicionario_temas, dicionario_social;

    Grafo grafo_temas('!', &dicionario_temas);
    Grafo grafo_social('!', &dicionario_social);

    while(cin>>comando){
        if(comando == "A"){
            char modo;
            cin>>modo;
            if(modo != 'M' && modo != 'L'){
                cout<<"ERRO: ENTRADA INESPERADA: "<<modo<<" (ESPERAVA-SE 'M' OU 'S')"<<endl;
            }
            else{
                grafo_temas.mudar_representacao(modo);
                grafo_social.mudar_representacao(modo);
            }
            cout<<comando<<" "<<modo<<endl;
        }
        else if(comando == "T"){
            string nome;
            char tipo;
            cin>>nome>>tipo;
            Tema* novo_tema = new Tema(nome, tipo);
            dicionario_temas.add_tema(novo_tema, grafo_temas.add_entidade(novo_tema->get_identificador(), 'T'));
            cout<<comando<<" "<<novo_tema->get_identificador()<<endl;
        }
        else if(comando == "U"){
            string nome;
            int idade;
            cin>>nome>>idade;

            Usuario* novo_usuario = new Usuario(nome, idade);
            dicionario_temas.add_usuario(novo_usuario, grafo_temas.add_entidade(novo_usuario->get_identificador(), 'U'));
            dicionario_social.add_usuario(novo_usuario, grafo_social.add_entidade(novo_usuario->get_identificador(), 'U'));

            int ID_tema;
            while(cin>>ID_tema){
                grafo_temas.set_relacao(novo_usuario->get_identificador(), 'U', ID_tema, 'T', true);
            }
            cout<<comando<<" "<<novo_usuario->get_identificador()<<endl;
        }
        else if(comando == "S"){
            int ID_1, ID_2;
            cin>>ID_1>>ID_2;

            grafo_social.set_relacao(ID_1, 'U', ID_2, 'U', true);
            cout<<comando<<" "<<dicionario_social.get_usuario(ID_1)->get_nome()<<" "<<dicionario_social.get_usuario(ID_2)->get_nome()<<endl;
        }
        else if(comando == "R"){
            int ID_1, ID_2;
            cin>>ID_1>>ID_2;

            grafo_social.set_relacao(ID_1, 'U', ID_2, 'U', false);
            cout<<comando<<" "<<dicionario_social.get_usuario(ID_1)->get_nome()<<" "<<dicionario_social.get_usuario(ID_2)->get_nome()<<endl;
        }
    }

    return 0;
}