#ifndef DICIONARIO_H
#define DICIONARIO_H

#include "usuario.hpp"
#include "tema.hpp"
#include "grafo.hpp"

struct dados_usuario{
    Usuario* usuario;
    Raiz_no* no;
};
struct dados_tema{
    Tema* tema;
    Raiz_no* no;
};

class Dicionario{
private:
    dados_usuario* usuarios;
    dados_tema* temas;


public:
    Dicionario();
    ~Dicionario();

    void add_usuario(Usuario* new_user);
    void add_tema(Tema* new_tema);

    Raiz_no* get_no_usuario(int indice) const;
    Raiz_no* get_no_tema(int indice) const;

    void set_no_usuario(int indice, Raiz_no* new_no);
    void set_no_tema(int indice, Raiz_no* new_no);
};



#endif