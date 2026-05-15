#include "usuario.hpp"

Usuario::Usuario(): Entidade(-1, "USUARIO_INVALIDO"), idade(-1){}

Usuario::Usuario(std::string nome, int idade): Entidade(num_usuarios, nome), idade(idade){
    num_usuarios++;
}

void Usuario::print_dados() const{
    std::cout<<"Usuario "<<this->get_identificador()<<" : "<<this->get_nome()<<std::endl;
}

int Usuario::get_idade() const{
    return this->idade;
}
