#include <iostream>
#include <string>
#include <sstream>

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
    bool comando_digitado_correto;

    stringstream linha_entrada;
    string string_entrada;
    string comando;

    Dicionario dicionario_temas, dicionario_social;

    Grafo grafo_temas('!', &dicionario_temas);
    Grafo grafo_social('!', &dicionario_social);
    
    while(getline(cin, string_entrada)){
        linha_entrada<<string_entrada;
        linha_entrada>>comando;
        comando_digitado_correto = false;
        if(comando == "U"){
            comando_digitado_correto = true;
            string nome;
            int idade;
            linha_entrada>>nome>>idade;

            Usuario* novo_usuario = new Usuario(nome, idade);
            dicionario_temas.add_usuario(novo_usuario, grafo_temas.add_entidade(novo_usuario->get_identificador(), 'U'));
            dicionario_social.add_usuario(novo_usuario, grafo_social.add_entidade(novo_usuario->get_identificador(), 'U'));

            int ID_tema;
            while(linha_entrada>>ID_tema){
                grafo_temas.set_relacao(novo_usuario->get_identificador(), 'U', ID_tema, 'T', true);
                grafo_temas.set_relacao(ID_tema, 'T', novo_usuario->get_identificador(), 'U', true);
            }
            cout<<"U "<<novo_usuario->get_identificador()<<endl;
        }
        if(comando == "T"){
            comando_digitado_correto = true;
            string nome;
            char tipo;
            linha_entrada>>nome>>tipo;
            Tema* novo_tema = new Tema(nome, tipo);
            dicionario_temas.add_tema(novo_tema, grafo_temas.add_entidade(novo_tema->get_identificador(), 'T'));
            cout<<comando<<" "<<novo_tema->get_identificador()<<endl;
        }
        if(comando == "A"){
            comando_digitado_correto = true;
            char modo;
            linha_entrada>>modo;
            if(modo != 'M' && modo != 'L'){
                cout<<"ERRO: ENTRADA INESPERADA: "<<modo<<" (ESPERAVA-SE 'M' OU 'S')"<<endl;
            }
            else{
                grafo_temas.mudar_representacao(modo);
                grafo_social.mudar_representacao(modo);
            }
            cout<<comando<<" "<<modo<<endl;
        }
        if(comando == "S"){
            comando_digitado_correto = true;
            int ID_1, ID_2;
            linha_entrada>>ID_1>>ID_2;

            grafo_social.set_relacao(ID_1, 'U', ID_2, 'U', true);
            cout<<comando<<" "<<dicionario_social.get_usuario(ID_1)->get_nome()<<" "<<dicionario_social.get_usuario(ID_2)->get_nome()<<endl;
        }
        if(comando == "R"){
            comando_digitado_correto = true;
            int ID_1, ID_2;
            linha_entrada>>ID_1>>ID_2;

            grafo_social.set_relacao(ID_1, 'U', ID_2, 'U', false);
            cout<<comando<<" "<<dicionario_social.get_usuario(ID_1)->get_nome()<<" "<<dicionario_social.get_usuario(ID_2)->get_nome()<<endl;
        }
        if(comando == "LT")
        {
            comando_digitado_correto = true;
            int ID_usuario;
            linha_entrada>>ID_usuario;
            int* vetor = grafo_temas.IDs_seguidos_por(ID_usuario);
            if(vetor == nullptr){
                cout<<"ERRO: Vetor retornado nulo"<<endl;
                continue;
            }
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
            delete[] vetor;
        }
        if(comando == "LC"){
            comando_digitado_correto = true;
            int ID_usuario;
            linha_entrada>>ID_usuario;    
            int* vetor = grafo_social.IDs_seguidores_de(ID_usuario);
            if(vetor == nullptr){
                cout<<"ERRO: Vetor retornado nulo"<<endl;
                continue;
            }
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
            delete[] vetor;
        }
        if(comando == "LS"){
            comando_digitado_correto = true;
            int ID_usuario;
            linha_entrada>>ID_usuario;
            int* vetor = grafo_social.IDs_seguidos_por(ID_usuario);
            if(vetor == nullptr){
                cout<<"ERRO: Vetor retornado nulo"<<endl;
                continue;
            }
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
            delete[] vetor;
        }
        if(comando == "LA"){
            comando_digitado_correto = true;
            int ID_usuario;
            linha_entrada>>ID_usuario;
            int* vetor = grafo_social.IDs_amigos_de(ID_usuario);
            if(vetor == nullptr){
                cout<<"ERRO: Vetor retornado nulo"<<endl;
                continue;
            }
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
            delete[] vetor;
        }
        if(comando == "Q"){
            comando_digitado_correto = true;
            int ID_1, ID_2;
            linha_entrada>>ID_1>>ID_2;
            Usuario* usuario_1 = dicionario_social.get_usuario(ID_1);
            if(usuario_1 == nullptr){
                cout<<"ERRO: USUARIO DE ID "<<ID_1<<" NAO PODE SER ENCONTRADO"<<endl;
                continue;
            }
            Usuario* usuario_2 = dicionario_social.get_usuario(ID_2);
            if(usuario_2 == nullptr){
                cout<<"ERRO: USUARIO DE ID "<<ID_2<<" NAO PODE SER ENCONTRADO"<<endl;
                continue;
            }
            cout<<comando<<" "<<usuario_1->get_nome()<<" "<<usuario_2->get_nome()<<" "<<grafo_social.relacao_seguimento_de(ID_1, ID_2)<<endl;
        }
        if(comando == "G"){
            comando_digitado_correto = true;
            int ID_usuario, ID_tema;
            linha_entrada>>ID_usuario>>ID_tema;
            Usuario* usuario = dicionario_temas.get_usuario(ID_usuario);
            if(usuario == nullptr){
                cout<<"ERRO: USUARIO DE ID "<<ID_usuario<<" NAO PODE SER ENCONTRADO"<<endl;
                continue;
            }
            Tema* tema = dicionario_temas.get_tema(ID_tema);
            if(tema == nullptr){
                cout<<"ERRO: TEMA DE ID "<<ID_tema<<" NAO PODE SER ENCONTRADO"<<endl;
                continue;
            }
            cout<<comando<<" "<<usuario->get_nome()<<" "<<tema->get_nome()<<" "<<grafo_temas.interesse_de_em(ID_usuario, 'U', ID_tema, 'T')<<endl;
        }
        if(comando == "F"){
            comando_digitado_correto = true;
            int ID_tema;
            linha_entrada>>ID_tema;
            Tema* tema = dicionario_temas.get_tema(ID_tema);
            if(tema == nullptr){
                cout<<"ERRO: TEMA DE ID "<<ID_tema<<" NAO PODE SER ENCONTRADO"<<endl;
                continue;
            }

            cout<<comando<<" "<<tema->get_nome()<<" "<<grafo_temas.num_interessados_em(ID_tema)<<endl;
        }
        if(comando == "print"){
            comando_digitado_correto = true;
            cout<<"GRAFO DE TEMAS:"<<endl;
            grafo_temas.print_grafo();
            cout<<"GRAFO SOCIAL:"<<endl;
            grafo_social.print_grafo();
        }
        if(comando == "quit"){
            break;
        }
        if(!comando_digitado_correto){
            cout<<"ERRO: ENTRADA INVALIDA: COMANDO INSERIDO NAO ESPERADO ("<<comando<<") - main"<<endl;
        }
        linha_entrada.str("");
        linha_entrada.clear();
    }

    dicionario_temas.delete_temas();
    dicionario_social.delete_usuarios();

    return 0;
}