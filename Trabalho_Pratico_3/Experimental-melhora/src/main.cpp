#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>

#include "arvores.hpp"
#include "compra.hpp"
#include "entidade.hpp"
#include "produto.hpp"
#include "reposicao.hpp"
#include "usuario.hpp"

#define cin entrada_dados

using namespace std;
int main(){

    ifstream entrada_dados("/home/enzo/Desktop/input_tp3.txt");
    

    cout << setprecision(2) << fixed;

    //DEFINIÇÃO DE RELATIVOS A USUÁRIO
    int num_usuarios = 0;
    Arvore* id_usuario = new Arvore(false);
    Super_Arvore* nome_usuario = new Super_Arvore('s');
    Super_Arvore* idade_u = new Super_Arvore('i');
    Super_Arvore* cidade_u = new Super_Arvore('s');
    Super_Arvore* estado_u = new Super_Arvore('s');
    Super_Arvore* nacionalidade_u = new Super_Arvore('s');

    //DEFINIÇÃO DE RELATIVOS A PRODUTO
    int num_produtos = 0;
    Arvore* id_produto = new Arvore(false);
    Super_Arvore* nome_produto = new Super_Arvore('s');
    Super_Arvore* categoria_p = new Super_Arvore('s');
    Super_Arvore* marca_p = new Super_Arvore('s');
    Super_Arvore* condicao_p = new Super_Arvore('s');

    //DEFINIÇÃO DE RELATIVOS A REPOSIÇÃO
    int num_reposicoes = 0;
    Arvore* id_reposicao = new Arvore(false);
    Super_Arvore* timestamp_reposicao = new Super_Arvore('i');
    Super_Arvore* id_prod_restocados = new Super_Arvore('i');

    //DEFINIÇÃO DE RELATIVOS A COMPRA
    int num_compras = 0;
    Arvore* id_compra = new Arvore(false);
    Super_Arvore* timestamp_compra = new Super_Arvore('i');
    Super_Arvore* id_prod_comprado = new Super_Arvore('i');
    Super_Arvore* id_usuar_compra = new Super_Arvore('i');


    bool entrada_valida = false;
    string string_entrada;
    stringstream entrada;
    string comando;

    while(getline(cin, string_entrada)){
        entrada.str("");
        entrada.clear();
        entrada<<string_entrada;
        entrada>>comando;
        if(comando == "U"){
            entrada_valida = true;
            string nome, cidade, estado, nacionalidade;
            int idade;
            entrada>>nome>>idade>>cidade>>estado>>nacionalidade;

            if(idade < 0){
                cout<<"ERRO: IDADE < 0 - main"<<endl;
                continue;
            }
            Usuario* novo_usur = new Usuario(num_usuarios, idade, nome, cidade, estado, nacionalidade);
            id_usuario->inserir_no(num_usuarios, novo_usur, nullptr, nullptr, id_usuario->get_raiz());

            Arvore* arv_especifica = nome_usuario->buscar_arvore(nome, nome_usuario->get_raiz());
            if(arv_especifica == nullptr){//PRIMEIRO USUARIO INSERIDO COM ESSE NOME
                arv_especifica = new Arvore(false);
                nome_usuario->inserir_no(nome, arv_especifica, nullptr, nullptr, nome_usuario->get_raiz());
            }
            arv_especifica->inserir_no(num_usuarios, novo_usur, nullptr, nullptr, arv_especifica->get_raiz());

            arv_especifica = idade_u->buscar_arvore(idade, idade_u->get_raiz());
            if(arv_especifica == nullptr){//PRIMEIRO USUARIO INSERIDO COM ESSA IDADE
                arv_especifica = new Arvore(false);
                idade_u->inserir_no(idade, arv_especifica, nullptr, nullptr, idade_u->get_raiz());
            }
            arv_especifica->inserir_no(num_usuarios, novo_usur, nullptr, nullptr, arv_especifica->get_raiz());

            arv_especifica = cidade_u->buscar_arvore(cidade, cidade_u->get_raiz());
            if(arv_especifica == nullptr){//PRIMEIRO USUARIO INSERIDO DESSA CIDADE
                arv_especifica = new Arvore(false);
                cidade_u->inserir_no(cidade, arv_especifica, nullptr, nullptr, cidade_u->get_raiz());
            }
            arv_especifica->inserir_no(num_usuarios, novo_usur, nullptr, nullptr, arv_especifica->get_raiz());

            arv_especifica = estado_u->buscar_arvore(estado, estado_u->get_raiz());
            if(arv_especifica == nullptr){//PRIMEIRO USUARIO INSERIDO DESSE ESTADO
                arv_especifica = new Arvore(false);
                estado_u->inserir_no(estado, arv_especifica, nullptr, nullptr, estado_u->get_raiz());
            }
            arv_especifica->inserir_no(num_usuarios, novo_usur, nullptr, nullptr, arv_especifica->get_raiz());

            arv_especifica = nacionalidade_u->buscar_arvore(nacionalidade, nacionalidade_u->get_raiz());
            if(arv_especifica == nullptr){//PRIMEIRO USUARIO INSERIDO COM ESSA NACIONALIDADE
                arv_especifica = new Arvore(false);
                nacionalidade_u->inserir_no(nacionalidade, arv_especifica, nullptr, nullptr, nacionalidade_u->get_raiz());
            }
            arv_especifica->inserir_no(num_usuarios, novo_usur, nullptr, nullptr, arv_especifica->get_raiz());

            //USUÁRIO INSERIDO EM TODAS AS ARVORES
            //cout<<"U "<<num_usuarios<<endl;
            num_usuarios++;

            int num1=0,num2=0,num3=0,num4=0,num5=0;
            nome_usuario->contar_elementos_arvore(num1, nome_usuario->get_raiz());
            idade_u->contar_elementos_arvore(num2, idade_u->get_raiz());
            cidade_u->contar_elementos_arvore(num3, cidade_u->get_raiz());
            estado_u->contar_elementos_arvore(num4, estado_u->get_raiz());
            nacionalidade_u->contar_elementos_arvore(num5, nacionalidade_u->get_raiz());
            cout<<"============== DADOS SA DE USUARIOS =============="<<endl;
            cout<<"nome - "<<nome_usuario->get_altura_arvore()<<" | "<<num1<<endl;
            cout<<"idade - "<<idade_u->get_altura_arvore()<<" | "<<num2<<endl;
            cout<<"cidade - "<<cidade_u->get_altura_arvore()<<" | "<<num3<<endl;
            cout<<"estado - "<<estado_u->get_altura_arvore()<<" | "<<num4<<endl;
            cout<<"nacionalidade - "<<nacionalidade_u->get_altura_arvore()<<" | "<<num5<<endl;
            cout<<"=================================================="<<endl<<endl;
        }
        if(comando == "P"){
            entrada_valida = true;
            string nome, categoria, marca, condicao;
            float preco;
            int qtd_inicial;
            entrada>>nome>>preco>>qtd_inicial>>categoria>>marca>>condicao;
            if(preco < 0){
                cout<<"ERRO: PRODUTO INSERIDO COM PRECO < 0 - main"<<endl;
                continue;
            }
            if(qtd_inicial < 0){
                cout<<"ERRO: PRODUTO INSERIDO COM QTD_INICIAL < 0 - main"<<endl;
                continue;
            }

            Produto* novo_prod = new Produto(num_produtos, preco, qtd_inicial, nome, categoria, marca, condicao);
            id_produto->inserir_no(num_produtos, novo_prod, nullptr, nullptr, id_produto->get_raiz());

            Arvore* arvore_especifica = nome_produto->buscar_arvore(nome, nome_produto->get_raiz());
            if(arvore_especifica == nullptr){//PRIMEIRO PRODUTO INSERIDO COM ESSE NOME
                arvore_especifica = new Arvore(false);
                nome_produto->inserir_no(nome, arvore_especifica, nullptr, nullptr, nome_produto->get_raiz());
            }
            arvore_especifica->inserir_no(num_produtos, novo_prod, nullptr, nullptr, arvore_especifica->get_raiz());

            arvore_especifica = categoria_p->buscar_arvore(categoria, categoria_p->get_raiz());
            if(arvore_especifica == nullptr){//PRIMEIRO PRODUTO INSERIDO COM ESSA CATEGORIA
                arvore_especifica = new Arvore(false);
                categoria_p->inserir_no(categoria, arvore_especifica, nullptr, nullptr, categoria_p->get_raiz());
            }
            arvore_especifica->inserir_no(num_produtos, novo_prod, nullptr, nullptr, arvore_especifica->get_raiz());

            arvore_especifica = marca_p->buscar_arvore(marca, marca_p->get_raiz());
            if(arvore_especifica == nullptr){//PRIMEIRO PRODUTO INSERIDO DESSA MARCA
                arvore_especifica = new Arvore(false);
                marca_p->inserir_no(marca, arvore_especifica, nullptr, nullptr, marca_p->get_raiz());
            }
            arvore_especifica->inserir_no(num_produtos, novo_prod, nullptr, nullptr, arvore_especifica->get_raiz());

            arvore_especifica = condicao_p->buscar_arvore(condicao, condicao_p->get_raiz());
                if(arvore_especifica == nullptr){//PRIMEIRO PRODUTO INSERIDO COM ESSA CONDICAO
                arvore_especifica = new Arvore(false);
                condicao_p->inserir_no(condicao, arvore_especifica, nullptr, nullptr, condicao_p->get_raiz());
            }
            arvore_especifica->inserir_no(num_produtos, novo_prod, nullptr, nullptr, arvore_especifica->get_raiz());

            //PRODUTO INSERIDO EM TODAS AS ARVORES
            //cout<<"P "<<num_produtos<<endl;
            num_produtos++;

            int num1=0,num2=0,num3=0,num4=0;
            nome_produto->contar_elementos_arvore(num1, nome_produto->get_raiz());
            categoria_p->contar_elementos_arvore(num2, categoria_p->get_raiz());
            marca_p->contar_elementos_arvore(num3, marca_p->get_raiz());
            condicao_p->contar_elementos_arvore(num4, condicao_p->get_raiz());
            cout<<"============== DADOS SA DE PRODUTOS =============="<<endl;
            cout<<"nome - "<<nome_produto->get_altura_arvore()<<" | "<<num1<<endl;
            cout<<"categoria - "<<categoria_p->get_altura_arvore()<<" | "<<num2<<endl;
            cout<<"marca - "<<marca_p->get_altura_arvore()<<" | "<<num3<<endl;
            cout<<"condicao - "<<condicao_p->get_altura_arvore()<<" | "<<num4<<endl;
            cout<<"=================================================="<<endl<<endl;
        }
        if(comando == "R"){
            entrada_valida = true;
            int timestamp;
            entrada>>timestamp;
            if(timestamp < 0){
                cout<<"ERRO: REPOSICAO INSERIDA COM TIMESTAMP < 0 - main"<<endl;
                continue;
            }
            Reposicao* nova_reposicao = new Reposicao(num_reposicoes, timestamp);
            id_reposicao->inserir_no(num_reposicoes, nova_reposicao, nullptr, nullptr, id_reposicao->get_raiz());

            Arvore* arvore_especifica = timestamp_reposicao->buscar_arvore(timestamp, timestamp_reposicao->get_raiz());
            if(arvore_especifica == nullptr){
                arvore_especifica = new Arvore(false);
                timestamp_reposicao->inserir_no(timestamp, arvore_especifica, nullptr, nullptr, timestamp_reposicao->get_raiz());
            }
            arvore_especifica->inserir_no(num_reposicoes, nova_reposicao, nullptr, nullptr, arvore_especifica->get_raiz());

            int id, quant;
            while(entrada>>id>>quant){
                Produto* produto = (Produto*)id_produto->buscar_entidade(id, id_produto->get_raiz());
                if(produto == nullptr){
                    cout<<"ERRO: NAO FOI ENCONTRADO PRODUTO COM ID "<<id<<" - main"<<endl;
                    continue;
                }
                produto->mudar_estoque(quant);

                nova_reposicao->inserir_entidade(produto);
                nova_reposicao->atualizar_no(id, quant);

                arvore_especifica = id_prod_restocados->buscar_arvore(id, id_prod_restocados->get_raiz());
                if(arvore_especifica == nullptr){
                    arvore_especifica = new Arvore(false);
                    id_prod_restocados->inserir_no(id, arvore_especifica, nullptr, nullptr, id_prod_restocados->get_raiz());
                }
                arvore_especifica->inserir_no(num_reposicoes, nova_reposicao, nullptr, nullptr, arvore_especifica->get_raiz());
            }

            //REPOSICAO INSERIDA EM TODAS AS ARVORES
            //cout<<"R "<<num_reposicoes<<endl;
            num_reposicoes++;

            int num1=0,num2=0;
            timestamp_reposicao->contar_elementos_arvore(num1, timestamp_reposicao->get_raiz());
            id_prod_restocados->contar_elementos_arvore(num2, id_prod_restocados->get_raiz());
            cout<<"============== DADOS SA DE REPOSICOES =============="<<endl;
            cout<<"timestamp - "<<timestamp_reposicao->get_altura_arvore()<<" | "<<num1<<endl;
            cout<<"id_produto - "<<id_prod_restocados->get_altura_arvore()<<" | "<<num2<<endl;
            cout<<"=================================================="<<endl<<endl;
        }
        if(comando == "C"){
            entrada_valida = true;
            bool compra_invalida = false, erro_leitura = false;
            int timestamp, id_us;
            entrada>>timestamp>>id_us;
            Usuario* usuario = (Usuario*)id_usuario->buscar_entidade(id_us, id_usuario->get_raiz());
            if(usuario == nullptr){
                cout<<"ERRO: USUARIO COM ID "<<id_us<<" NAO ENCONTRADO PARA COMPRA - main"<<endl;
                continue;
            }

            int id_prod, quant;
            while(entrada>>id_prod>>quant){
                if(id_prod < 0){
                    cout<<"ERRO: ID INSERIDO EM COMRA < 0 - main"<<endl;
                    erro_leitura = true;
                    break;
                }
                if(quant < 0){
                    cout<<"ERRO: QUANT INSERIDO EM COMPRA < 0 - main"<<endl;
                    erro_leitura = true;
                    break;
                }
                Produto* produto = (Produto*)id_produto->buscar_entidade(id_prod, id_produto->get_raiz());
                if(produto == nullptr){
                    cout<<"ERRO: PRODUTO COM ID "<<id_prod<<" NAO ENCONTRADO PARA COMPRA - main"<<endl;
                    erro_leitura = true;
                    break;
                }
                if(produto->get_estoque() < quant){
                    compra_invalida = true;
                    break;
                }
            }
            if(erro_leitura){
                continue;
            }
            if(compra_invalida){
                cout<<"C INV"<<endl;
                continue;
            }

            //CONFIRMACAO QUE COMPRA PODE SER EFETUADA

            entrada.clear();
            entrada.seekg(0, std::ios::beg);
            entrada>>comando>>timestamp>>id_us;

            Compra* nova_compra = new Compra(num_compras, timestamp, id_us);
            id_compra->inserir_no(num_compras, nova_compra, nullptr, nullptr, id_compra->get_raiz());

            Arvore* arvore_especifica = timestamp_compra->buscar_arvore(timestamp, timestamp_compra->get_raiz());
            if(arvore_especifica == nullptr){//PRIMEIRA COMPRA COM ESSE TIMESTAMP
                arvore_especifica = new Arvore(false);
                timestamp_compra->inserir_no(timestamp, arvore_especifica, nullptr, nullptr, timestamp_compra->get_raiz());
            }
            arvore_especifica->inserir_no(num_compras, nova_compra, nullptr, nullptr, arvore_especifica->get_raiz());

            arvore_especifica = id_usuar_compra->buscar_arvore(id_us, id_usuar_compra->get_raiz());
            if(arvore_especifica == nullptr){//PRIMEIRA COMPRA DESSE USUARIO
                arvore_especifica = new Arvore(false);
                id_usuar_compra->inserir_no(id_us, arvore_especifica, nullptr, nullptr, id_usuar_compra->get_raiz());
            }
            arvore_especifica->inserir_no(num_compras, nova_compra, nullptr, nullptr, arvore_especifica->get_raiz());

            while(entrada>>id_prod>>quant){
                Produto* produto = (Produto*)id_produto->buscar_entidade(id_prod, id_produto->get_raiz());
                produto->mudar_estoque((-1)*quant);

                nova_compra->inserir_entidade(produto);
                nova_compra->atualizar_no(id_prod, quant);

                Arvore* arvore_usuario = usuario->get_arvore();
                if(arvore_usuario == nullptr){//PRIMEIRA COMPRA JAMAIS FEITA PELO USUARIO
                    usuario->inserir_entidade(produto);
                    usuario->atualizar_no(id_prod, quant);
                }
                else{
                    if(arvore_usuario->buscar_entidade(id_prod, arvore_usuario->get_raiz()) == nullptr){ //PRIMEIRA COMPRA DESSE PRODUTO POR ESSE USUARIO
                        usuario->inserir_entidade(produto);
                    }
                    usuario->atualizar_no(id_prod, quant);
                }

                Arvore* arvore_produto = produto->get_arvore();
                if(arvore_produto == nullptr){//PRIMEIRA COMPRA JAMAIS FEITA DESSE PRODUTO
                    produto->inserir_entidade(usuario);
                    produto->atualizar_no(id_us, quant);
                }
                else{
                    if(arvore_produto->buscar_entidade(id_us, arvore_produto->get_raiz()) == nullptr){//PRIMEIRA COMPRA DESSE PRODUTO POR ESSE USUARIO
                        produto->inserir_entidade(usuario);
                    }
                    produto->atualizar_no(id_us, quant);
                }

                arvore_especifica = id_prod_comprado->buscar_arvore(id_prod, id_prod_comprado->get_raiz());
                if(arvore_especifica == nullptr){//PRIMEIRA COMPRA DESSE PRODUTO
                    arvore_especifica = new Arvore(false);
                    id_prod_comprado->inserir_no(id_prod, arvore_especifica, nullptr, nullptr, id_prod_comprado->get_raiz());
                }
                arvore_especifica->inserir_no(num_compras, nova_compra, nullptr, nullptr, arvore_especifica->get_raiz());
            }

            //COMPRA INSERIDA EM TODAS AS ARVORES
            cout<<"C "<<num_compras<<endl;
            num_compras++;

            int num1=0,num2=0,num3=0;
            timestamp_compra->contar_elementos_arvore(num1, timestamp_compra->get_raiz());
            id_prod_comprado->contar_elementos_arvore(num2, id_prod_comprado->get_raiz());
            id_usuar_compra->contar_elementos_arvore(num3, id_usuar_compra->get_raiz());
            cout<<"============== DADOS SA DE COMPRAS =============="<<endl;
            cout<<"timestamp - "<<timestamp_compra->get_altura_arvore()<<" | "<<num1<<endl;
            cout<<"id_produto - "<<id_prod_comprado->get_altura_arvore()<<" | "<<num2<<endl;
            cout<<"id_usuario - "<<id_usuar_compra->get_altura_arvore()<<" | "<<num3<<endl;
            cout<<"=================================================="<<endl<<endl;
        }
        if(comando == "LU"){
            entrada_valida = true;
            string atributo;
            int int_valor_atributo;
            string string_valor_atributo;
            Arvore* resultado_busca = nullptr;

            while(entrada>>atributo){
                if(atributo == "id"){
                    entrada>>int_valor_atributo;
                    Usuario* usuario = (Usuario*)id_usuario->buscar_entidade(int_valor_atributo, id_usuario->get_raiz());
                    if(usuario == nullptr){//USUÁRIO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){//USUÁRIO EXISTE E ÁRVORE DE RESULTADO NÃO FOI CRIADA
                        resultado_busca = new Arvore(false);
                        resultado_busca->inserir_no(int_valor_atributo, usuario, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    else{
                        if(resultado_busca->buscar_entidade(int_valor_atributo, resultado_busca->get_raiz()) == nullptr){//USUÁRIO EXISTE E ARVORE DE RESULTADO NÃO O CONTEM
                            resultado_busca->resetar_raiz();
                            break;
                        }
                        else{//USUÁRIO EXISTE E ARVORE DE RESULTADO O CONTEM
                            resultado_busca->resetar_raiz();
                            resultado_busca->inserir_no(int_valor_atributo, usuario, nullptr, nullptr, resultado_busca->get_raiz());
                        }
                    }
                }
                else if(atributo == "nome"){
                    entrada>>string_valor_atributo;
                    Arvore* arvore_nova = nome_usuario->buscar_arvore(string_valor_atributo, nome_usuario->get_raiz());
                    if(arvore_nova == nullptr){//USUARIO COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else if(atributo == "idade"){
                    entrada>>int_valor_atributo;
                    Arvore* arvore_nova = idade_u->buscar_arvore(int_valor_atributo, idade_u->get_raiz());
                    if(arvore_nova == nullptr){//USUARIO COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else if(atributo == "cidade"){
                    entrada>>string_valor_atributo;
                    Arvore* arvore_nova = cidade_u->buscar_arvore(string_valor_atributo, cidade_u->get_raiz());
                    if(arvore_nova == nullptr){//USUARIO COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else if(atributo == "estado"){
                    entrada>>string_valor_atributo;
                    Arvore* arvore_nova = estado_u->buscar_arvore(string_valor_atributo, estado_u->get_raiz());
                    if(arvore_nova == nullptr){//USUARIO COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else if(atributo == "nacionalidade"){
                    entrada>>string_valor_atributo;
                    Arvore* arvore_nova = nacionalidade_u->buscar_arvore(string_valor_atributo, nacionalidade_u->get_raiz());
                    if(arvore_nova == nullptr){//USUARIO COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else{
                    cout<<"ERRO: ENTRADA INVALIDA PARA PARAMETRO DE BUSCA : "<<atributo<<" - main"<<endl;
                    break;
                }
            }
            if(resultado_busca == nullptr){
                cout<<"LU VAZIO"<<endl;
                continue;
            }
            if(resultado_busca->get_raiz() == nullptr){//INTERSECCAO VAZIA
                cout<<"LU VAZIO"<<endl;
                continue;
            }
            int posicao = 0;
            resultado_busca->print_arvore(resultado_busca->get_raiz(), posicao);

            resultado_busca->limpar_arvore(resultado_busca->get_raiz());
            delete resultado_busca;
        }
        if(comando == "LP"){
            entrada_valida = true;
            string atributo;
            int int_valor_atributo;
            string string_valor_atributo;
            Arvore* resultado_busca = nullptr;
            while(entrada>>atributo){
                if(atributo == "id"){
                    entrada>>int_valor_atributo;
                    Produto* produto = (Produto*)id_produto->buscar_entidade(int_valor_atributo, id_produto->get_raiz());
                    if(produto == nullptr){//PRODUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){//PRODUTO EXISTE MAS RESULTADO NAO INCIALIZADO
                        resultado_busca = new Arvore(false);
                        resultado_busca->inserir_no(int_valor_atributo, produto, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    else{
                        if(resultado_busca->buscar_entidade(int_valor_atributo, resultado_busca->get_raiz()) == nullptr){//PRODUTO EXISTE E NAO ESTA NO RESULTADO
                            resultado_busca->resetar_raiz();
                            break;
                        }
                        else{//PRODUTO EXISTE E ESTA NO RESULTADO
                            resultado_busca->resetar_raiz();
                            resultado_busca->inserir_no(int_valor_atributo, produto, nullptr, nullptr, resultado_busca->get_raiz());
                        }
                    }
                }
                else if(atributo == "nome"){
                    entrada>>string_valor_atributo;
                    Arvore* arvore_nova = nome_produto->buscar_arvore(string_valor_atributo, nome_produto->get_raiz());
                    if(arvore_nova == nullptr){//PRODUTO COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else if(atributo == "categoria"){
                    entrada>>string_valor_atributo;
                    Arvore* arvore_nova = categoria_p->buscar_arvore(string_valor_atributo, categoria_p->get_raiz());
                    if(arvore_nova == nullptr){//PRODUTO COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else if(atributo == "marca"){
                    entrada>>string_valor_atributo;
                    Arvore* arvore_nova = marca_p->buscar_arvore(string_valor_atributo, marca_p->get_raiz());
                    if(arvore_nova == nullptr){//PRODUTO COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else if(atributo == "condicao"){
                    entrada>>string_valor_atributo;
                    Arvore* arvore_nova = condicao_p->buscar_arvore(string_valor_atributo, condicao_p->get_raiz());
                    if(arvore_nova == nullptr){//PRODUTO COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else{
                    cout<<"ERRO: ENTRADA INVALIDA PARA PARAMETRO DE BUSCA : "<<atributo<<" - main"<<endl;
                    break;
                }
            }
            if(resultado_busca == nullptr){
                cout<<"LP VAZIO"<<endl;
                continue;
            }
            if(resultado_busca->get_raiz() == nullptr){
                cout<<"LP VAZIO"<<endl;
                continue;
            }
            int posicao = 0;
            resultado_busca->print_arvore(resultado_busca->get_raiz(), posicao);

            resultado_busca->limpar_arvore(resultado_busca->get_raiz());
            delete resultado_busca;
        }
        if(comando == "LC"){
            entrada_valida = true;
            string atributo;
            int int_valor_atributo;
            string string_valor_atributo;
            Arvore* resultado_busca = nullptr;
            while(entrada>>atributo){
                if(atributo == "id"){
                    entrada>>int_valor_atributo;
                    Compra* compra = (Compra*)id_compra->buscar_entidade(int_valor_atributo, id_compra->get_raiz());
                    if(compra == nullptr){//COMPRA NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){//PRODUTO EXISTE MAS RESULTADO NAO INCIALIZADO
                        resultado_busca = new Arvore(false);
                        resultado_busca->inserir_no(int_valor_atributo, compra, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    else{
                        if(resultado_busca->buscar_entidade(int_valor_atributo, resultado_busca->get_raiz()) == nullptr){//PRODUTO EXISTE E NAO ESTA NO RESULTADO
                            resultado_busca->resetar_raiz();
                            break;
                        }
                        else{//PRODUTO EXISTE E ESTA NO RESULTADO
                            resultado_busca->resetar_raiz();
                            resultado_busca->inserir_no(int_valor_atributo, compra, nullptr, nullptr, resultado_busca->get_raiz());
                        }
                    }
                }
                else if(atributo == "timestamp"){
                    entrada>>int_valor_atributo;
                    Arvore* arvore_nova = timestamp_compra->buscar_arvore(int_valor_atributo, timestamp_compra->get_raiz());
                    if(arvore_nova == nullptr){//COMPRA COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else if(atributo == "id_usuario"){
                    entrada>>int_valor_atributo;
                    Arvore* arvore_nova = id_usuar_compra->buscar_arvore(int_valor_atributo, id_usuar_compra->get_raiz());
                    if(arvore_nova == nullptr){//COMPRA COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else if(atributo == "id_produto"){
                    entrada>>int_valor_atributo;
                    Arvore* arvore_nova = id_prod_comprado->buscar_arvore(int_valor_atributo, id_prod_comprado->get_raiz());
                    if(arvore_nova == nullptr){//COMPRA COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else{
                    cout<<"ERRO: ENTRADA INVALIDA PARA PARAMETRO DE BUSCA : "<<atributo<<" - main"<<endl;
                    break;
                }
            }
            if(resultado_busca == nullptr){
                cout<<"LC VAZIO"<<endl;
                continue;
            }
            if(resultado_busca->get_raiz() == nullptr){
                cout<<"LC VAZIO"<<endl;
                continue;
            }
            int posicao = 0;
            resultado_busca->print_arvore(resultado_busca->get_raiz(), posicao);

            resultado_busca->limpar_arvore(resultado_busca->get_raiz());
            delete resultado_busca;
        }
        if(comando == "LR"){
            entrada_valida = true;
            string atributo;
            int int_valor_atributo;
            string string_valor_atributo;
            Arvore* resultado_busca = nullptr;
            while(entrada>>atributo){
                if(atributo == "id"){
                    entrada>>int_valor_atributo;
                    Reposicao* reposicao = (Reposicao*)id_reposicao->buscar_entidade(int_valor_atributo, id_reposicao->get_raiz());
                    if(reposicao == nullptr){//COMPRA NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){//PRODUTO EXISTE MAS RESULTADO NAO INCIALIZADO
                        resultado_busca = new Arvore(false);
                        resultado_busca->inserir_no(int_valor_atributo, reposicao, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    else{
                        if(resultado_busca->buscar_entidade(int_valor_atributo, resultado_busca->get_raiz()) == nullptr){//PRODUTO EXISTE E NAO ESTA NO RESULTADO
                            resultado_busca->resetar_raiz();
                            break;
                        }
                        else{//PRODUTO EXISTE E ESTA NO RESULTADO
                            resultado_busca->resetar_raiz();
                            resultado_busca->inserir_no(int_valor_atributo, reposicao, nullptr, nullptr, resultado_busca->get_raiz());
                        }
                    }
                }
                else if(atributo == "timestamp"){
                    entrada>>int_valor_atributo;
                    Arvore* arvore_nova = timestamp_reposicao->buscar_arvore(int_valor_atributo, timestamp_reposicao->get_raiz());
                    if(arvore_nova == nullptr){//REPOSICAO COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else if(atributo == "id_produto"){
                    entrada>>int_valor_atributo;
                    Arvore* arvore_nova = id_prod_restocados->buscar_arvore(int_valor_atributo, id_prod_restocados->get_raiz());
                    if(arvore_nova == nullptr){//REPOSICAO COM ESSE ATRIBUTO NEM SEQUER EXISTE NO SISTEMA
                        if(resultado_busca != nullptr){
                            resultado_busca->resetar_raiz();
                        }
                        break;
                    }
                    if(resultado_busca == nullptr){
                        resultado_busca = new Arvore(false);
                        arvore_nova->copiar_arvore(resultado_busca, arvore_nova->get_raiz());
                    }
                    else{
                        resultado_busca->interseccao_arvores(arvore_nova, nullptr, nullptr, resultado_busca->get_raiz());
                    }
                    if(resultado_busca->get_raiz() == nullptr){
                        break;
                    }
                }
                else{
                    cout<<"ERRO: ENTRADA INVALIDA PARA PARAMETRO DE BUSCA : "<<atributo<<" - main"<<endl;
                    break;
                }
            }
            if(resultado_busca == nullptr){
                cout<<"LR VAZIO"<<endl;
                continue;
            }
            if(resultado_busca->get_raiz() == nullptr){
                cout<<"LR VAZIO"<<endl;
                continue;
            }
            int posicao = 0;
            resultado_busca->print_arvore(resultado_busca->get_raiz(), posicao);

            resultado_busca->limpar_arvore(resultado_busca->get_raiz());
            delete resultado_busca;
        }
        if(!entrada_valida){
            cout<<"ERRO: ENTRADA INVALIDA: "<<comando<<" - Main"<<endl;
        }
        entrada_valida = false;
    }

    return 0;
}