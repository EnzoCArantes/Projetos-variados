#include <iostream>


#include "dicionario.hpp"
#include "entidade.hpp"
#include "grafo.hpp"
#include "tema.hpp"
#include "usuario.hpp"
#include "auxiliar.hpp"

using namespace std;

int Usuario::num_usuarios = 0;
int Tema::num_temas = 0;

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
        else if(comando == "LT")
        {
            int ID_usuario;
            cin>>ID_usuario;
            int* vetor = grafo_temas.IDs_seguidos_por(ID_usuario);
            int tamanho_vetor = 0;
            while(vetor[tamanho_vetor] != -1){
                tamanho_vetor++;
            }//O(tamanho_vetor), mas quick_sort seria O(tv * log(tv)) de qualquer jeito
            quick_sort(vetor, tamanho_vetor);

            cout<<comando<<" "<<dicionario_temas.get_usuario(ID_usuario)->get_nome();
            for(int i=0; i<tamanho_vetor; i++){
                cout<<" "<<dicionario_temas.get_tema(vetor[i])->get_nome();
            }
            cout<<endl;
            delete vetor;
        }
        else if(comando == "LC"){
            int ID_usuario;
            cin>>ID_usuario;
            int* vetor = grafo_social.IDs_seguidores_de(ID_usuario);
            int tamanho_vetor = 0;
            while(vetor[tamanho_vetor] != -1){
                tamanho_vetor++;
            }//O(tamanho_vetor), mas quick_sort seria O(tv * log(tv)) de qualquer jeito
            quick_sort(vetor, tamanho_vetor);

            cout<<comando<<" "<<dicionario_social.get_usuario(ID_usuario)->get_nome();
            for(int i=0; i<tamanho_vetor; i++){
                cout<<" "<<dicionario_social.get_usuario(vetor[i])->get_nome();
            }
            cout<<endl;
            delete vetor;
        }
        else if(comando == "LS"){
            int ID_usuario;
            cin>>ID_usuario;
            int* vetor = grafo_social.IDs_seguidos_por(ID_usuario);
            int tamanho_vetor = 0;
            while(vetor[tamanho_vetor] != -1){
                tamanho_vetor++;
            }//O(tamanho_vetor), mas quick_sort seria O(tv * log(tv)) de qualquer jeito
            quick_sort(vetor, tamanho_vetor);

            cout<<comando<<" "<<dicionario_social.get_usuario(ID_usuario)->get_nome();
            for(int i=0; i<tamanho_vetor; i++){
                cout<<" "<<dicionario_social.get_usuario(vetor[i])->get_nome();
            }
            cout<<endl;
            delete vetor;
        }
        else if(comando == "LA"){
            int ID_usuario;
            cin>>ID_usuario;
            int* vetor = grafo_social.IDs_amigos_de(ID_usuario);
            int tamanho_vetor = 0;
            while(vetor[tamanho_vetor] != -1){
                tamanho_vetor++;
            }//O(tamanho_vetor), mas quick_sort seria O(tv * log(tv)) de qualquer jeito
            quick_sort(vetor, tamanho_vetor);

            cout<<comando<<" "<<dicionario_social.get_usuario(ID_usuario)->get_nome();
            for(int i=0; i<tamanho_vetor; i++){
                cout<<" "<<dicionario_social.get_usuario(vetor[i])->get_nome();
            }
            cout<<endl;
            delete vetor;
        }
        else if(comando == "Q"){
            int ID_1, ID_2;
            cin>>ID_1>>ID_2;
            cout<<comando<<" "<<dicionario_social.get_usuario(ID_1)->get_nome()<<" "<<dicionario_social.get_usuario(ID_2)->get_nome()<<" "<<grafo_social.relacao_seguimento_de(ID_1, ID_2)<<endl;
        }
        else if(comando == "G"){
            int ID_usuario, ID_tema;
            cin>>ID_usuario>>ID_tema;
            cout<<comando<<" "<<dicionario_temas.get_usuario(ID_usuario)->get_nome()<<" "<<dicionario_temas.get_tema(ID_tema)->get_nome()<<" "<<grafo_temas.interesse_de_em(ID_usuario, 'U', ID_tema, 'T')<<endl;
        }
        else if(comando == "F"){
            int ID_tema;
            cin>>ID_tema;

            cout<<comando<<" "<<dicionario_temas.get_tema(ID_tema)->get_nome()<<" "<<grafo_temas.num_interessados_em(ID_tema)<<endl;
        }
        else{
            cout<<"ERRO: ENTRADA INVALIDA: COMANDO INSERIDO NAO ESPERADO ("<<comando<<") - main"<<endl;
        }
    }

    return 0;
}