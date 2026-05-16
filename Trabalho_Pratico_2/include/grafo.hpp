#ifndef GRAFO_H
#define GRAFO_H

#include "entidade.hpp"
#include "dicionario.hpp"
#include "auxiliar.hpp"

void limpar_lista(Raiz_no* raiz_head);

class Grafo{
private:
    Dicionario* dicionario;


    char representacao;

    No_matriz** matriz_adjacencia;
    int tamanho_matriz, ocupacao_matriz;

    Raiz_no* lista_adjacencia_head;
    Raiz_no* lista_adjacencia_usuario_end;
    Raiz_no* lista_adjacencia_tail;
    
    int num_usuarios, num_temas;
public:
    Grafo();
    Grafo(char representacao, Dicionario* dicionario);
    ~Grafo();

    void mudar_representacao(char nova_representacao);

    tupla_retorno* add_entidade(int identificador, char especializacao);

    void set_relacao(int ident_1, char espec_1, int ident_2, char espec_2, bool relacao);

    int* IDs_seguidores_de(int identificador) const; //SO SE APLICA A USUARIOS
    int* IDs_seguidos_por(int identificador) const; //SO SE APLICA A USUARIOS

    int interesse_de_em(int ident_1, char espec_1, int ident_2, char espec_2) const; //SE APLICA A USUARIOS && TEMAS
    int relacao_seguimento_de(int ident_1, int ident_2) const; //SO SE APLICA A USUARIOS
    int* IDs_amigos_de(int identificador) const; //SO SE APLICA A USUARIOS

    int num_interessados_em(int identificador) const; //SO SE APLICA A TEMAS

    void print_grafo() const;
};



#endif