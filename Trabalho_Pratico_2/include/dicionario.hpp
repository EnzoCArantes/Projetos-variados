#ifndef DICIONARIO_H
#define DICIONARIO_H

#include "usuario.hpp"
#include "tema.hpp"
#include "auxiliar.hpp"

class Dicionario{
private:
    dados_usuario* usuarios;
    dados_tema* temas;

    int tamanho_vetor_usuarios, ocupacao_vetor_usuarios;
    int tamanho_vetor_temas, ocupacao_vetor_temas;

public:
    Dicionario();
    ~Dicionario();

    void delete_usuarios();
    void delete_temas();

    void add_usuario(Usuario* new_usuario, tupla_retorno* dados);
    void add_tema(Tema* new_tema, tupla_retorno* dados);

    Usuario* get_usuario(int indice) const;
    Tema* get_tema(int indice) const;

    Raiz_no* get_no_usuario(int indice) const;
    Raiz_no* get_no_tema(int indice) const;

    int get_indice_usuario(int indice) const;
    int get_indice_tema(int indice) const;

    void set_no_usuario(int indice, Raiz_no* new_no);
    void set_no_tema(int indice, Raiz_no* new_no);

    void set_indice_usuario(int indice, int new_indice);
    void set_indice_tema(int indice, int new_indice);

    int get_num_usuarios() const;
    int get_num_temas() const;
};



#endif