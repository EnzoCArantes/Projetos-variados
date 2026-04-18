#include "acao.hpp"
#include "cliente.hpp"
#include "consulta.hpp"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <chrono>

using namespace std;

int Acao::num_acoes = 0;
int Acao::precos_size = 0;

int main()
{  
    string nome_arquivo;
    cin>>nome_arquivo;
    ifstream arquivo(nome_arquivo);
    ofstream saida("/home/enzo/Desktop/output.txt");
    if(!arquivo.is_open()){
        cout<<"Arquivo "<<nome_arquivo<<" nao pode ser aberto"<<endl;
        return -1;
    }

    string comando;
    Acao *acao_head = nullptr;
    Cliente *cliente_head = nullptr;

    int w = -1;

    bool metricas_possiveis[4]{false};

    bool metricas_inseridas = false;
    bool acoes_inseridas = false;
    bool clientes_inseridos = false;

    saida << setprecision(2) << fixed;

    auto start = std::chrono::steady_clock::now();

    while (arquivo >> comando)
    {
        if (!metricas_inseridas)
        {
            if (comando != "M")
            {
                saida << "Outro comando foi dado antes do esperado (Esperava-se M). Comando inserido: " << comando << endl;
                return -1; // Alguma outra instrucao foi dada antes da insercao das metricas
            }
            arquivo >> w;
            string metr;
            while (arquivo >> metr)
            {
                if (metr == "A")
                { // Todas as metricas foram inseridas e deve-se inserir as acoes
                    metricas_inseridas = true;
                    comando = metr;
                    break;
                }
                else
                {
                    if (metr == "RET")
                    {
                        metricas_possiveis[0] = true;
                    }
                    else if (metr == "AVGRET")
                    {
                        metricas_possiveis[1] = true;
                    }
                    else if (metr == "STAB")
                    {
                        metricas_possiveis[2] = true;
                    }
                    else if (metr == "CONS")
                    {
                        metricas_possiveis[3] = true;
                    }
                    else
                    {
                        saida << "Outro comando foi dado antes do esperado (Esperava-se uma das metricas definidas). Comando inserido: " << metr << endl;
                        return -1; // Entrada não esperada para metr
                    }
                }
            }
        }
        if (!acoes_inseridas)
        {
            while (comando == "A")
            {
                int identificador;
                arquivo >> identificador;
                if (identificador < 0)
                {
                    saida << "Identificador inserido invalido (Esperava-se > 0). Identificador inserido: " << identificador << endl;
                    return -1; // Valor identificador de acao invalido
                }

                if (acao_head == nullptr)
                {
                    acao_head = new Acao(identificador, w);
                }
                else
                {
                    Acao *buffer = acao_head;
                    while (buffer->get_prox_acao() != nullptr)
                    {
                        if (buffer->get_identificador() == identificador)
                        {
                            saida << "Identificador inserido ja usado por outra acao." << endl;
                            return -1; // Valor identificador ja existente para outra acao
                        }
                        buffer = buffer->get_prox_acao();
                    }
                    if (buffer->get_identificador() == identificador)
                    {
                        saida << "Identificador inserido ja usado por outra acao." << endl;
                        return -1; // Valor identificador ja existente para outra acao
                    }
                    buffer->set_prox_acao(new Acao(identificador, w));
                }
                arquivo >> comando;
            }
            acoes_inseridas = true;
            if (comando != "U")
            {
                saida << "Outro comando foi dado antes do esperado (Esperava-se U). Comando inserido: " << comando << endl;
                return -1; // Alguma outra instrucao foi dada apos a insercao das acoes
            }
        }
        if (!clientes_inseridos)
        {
            while (comando == "U")
            {
                int identificador;
                arquivo >> identificador;
                if (identificador < 0)
                {
                    saida << "Identificador inserido invalido (Esperava-se > 0). Identificador inserido: " << identificador << endl;
                    return -1; // Valor identificador de acao invalido
                }

                if (cliente_head == nullptr)
                {
                    cliente_head = new Cliente(identificador);
                }
                else
                {
                    Cliente *buffer = cliente_head;
                    while (buffer->get_prox_cliente() != nullptr)
                    {
                        if (buffer->get_identificador() == identificador)
                        {
                            saida << "Identificador inserido ja usado por outro cliente." << endl;
                            return -1; // Valor identificador ja existente para outro cliente
                        }
                        buffer = buffer->get_prox_cliente();
                    }
                    if (buffer->get_identificador() == identificador)
                    {
                        saida << "Identificador inserido ja usado por outro cliente." << endl;
                        return -1; // Valor identificador ja existente para outro cliente
                    }
                    buffer->set_prox_cliente(new Cliente(identificador));
                }
                arquivo >> comando;
            }
            clientes_inseridos = true;
        }
        if (metricas_inseridas && acoes_inseridas && clientes_inseridos)
        {
            if (comando == "M" || comando == "A" || comando == "U")
            {
                saida << "Outro comando foi dado após o esperado (Esperava-se P, B, V ou Q). Comando inserido: " << comando << endl;
                return -1; // Entrada de comando invalido; Metricas, Acoes e Clientes todos ja inseridos
            }
            else if (comando == "P")
            {
                int identificador;
                float preco;
                arquivo >> identificador >> preco;
                if (identificador < 0 || preco < 0)
                {
                    return -1; // Valor(es) informado(s) invalido(s)
                }
                Acao *buffer = acao_head;
                while (buffer->get_identificador() != identificador && buffer->get_prox_acao() != nullptr)
                {
                    buffer = buffer->get_prox_acao();
                }
                if (buffer == nullptr)
                {
                    saida << "Identificador inserido nao corresponde a nenhuma acao cadastrada. Identificador inserido: " << identificador << endl;
                    return -1; // Identificador informado nao corresponde a nenhuma acao do catalogo
                }
                else
                {
                    buffer->cotacao(preco);
                }
            }
            else if (comando == "B")
            {
                int ident_cliente, ident_acao;
                arquivo >> ident_cliente >> ident_acao;
                if (ident_cliente < 0 || ident_acao < 0)
                {
                    return -1; // Identificador(es) informado(s) invalido(s)
                }
                Cliente *cliente = cliente_head;
                Acao *acao = acao_head;
                while (cliente->get_identificador() != ident_cliente && cliente->get_prox_cliente() != nullptr)
                {
                    cliente = cliente->get_prox_cliente();
                }
                if (cliente == nullptr)
                {
                    return -1; // Identificador informado nao corresponde a nenhum cliente do sistema
                }
                while (acao->get_identificador() != ident_acao && acao->get_prox_acao() != nullptr)
                {
                    acao = acao->get_prox_acao();
                }
                if (acao == nullptr)
                {
                    return -1; // Identificador informado nao corresponde a nenhuma acao do catalogo
                }

                cliente->add_acao(acao->get_identificador());
            }
            else if (comando == "V")
            {
                int ident_cliente, ident_acao;
                arquivo >> ident_cliente >> ident_acao;
                if (ident_cliente < 0 || ident_acao < 0)
                {
                    return -1; // Identificador(es) informado(s) invalido(s)
                }
                Cliente *cliente = cliente_head;
                Acao *acao = acao_head;
                while (cliente->get_identificador() != ident_cliente && cliente->get_prox_cliente() != nullptr)
                {
                    cliente = cliente->get_prox_cliente();
                }
                if (cliente == nullptr)
                {
                    return -1; // Identificador informado nao corresponde a nenhum cliente do sistema
                }
                while (acao->get_identificador() != ident_acao && acao->get_prox_acao() != nullptr)
                {
                    acao = acao->get_prox_acao();
                }
                if (acao == nullptr)
                {
                    return -1; // Identificador informado nao corresponde a nenhuma acao do catalogo
                }

                cliente->rem_acao(acao->get_identificador());
            }
            else if (comando == "Q")
            {
                int id_consulta, id_cliente, n, num_metricas;
                arquivo >> id_consulta >> id_cliente >> n >> num_metricas;
                string metricas[num_metricas];
                float pesos[num_metricas];
                for (int i = 0; i < num_metricas; i++)
                { // Lembrar de fazer verificacao se metricas estao de acordo com previamente informado
                    arquivo >> metricas[i];
                    arquivo >> pesos[i];
                    if (metricas[i] == "RET" && !metricas_possiveis[0])
                    {
                        saida << "RET nao e uma metrica possivel segundo as especificacoes passadas em M." << endl;
                        return -1;
                    }
                    else if (metricas[i] == "AVGRET" && !metricas_possiveis[1])
                    {
                        saida << "AVGRET nao e uma metrica possivel segundo as especificacoes passadas em M." << endl;
                        return -1;
                    }
                    else if (metricas[i] == "STAB" && !metricas_possiveis[2])
                    {
                        saida << "STAB nao e uma metrica possivel segundo as especificacoes passadas em M." << endl;
                        return -1;
                    }
                    else if (metricas[i] == "CONS" && !metricas_possiveis[3])
                    {
                        saida << "CONS nao e uma metrica possivel segundo as especificacoes passadas em M." << endl;
                        return -1;
                    }
                }
                int num_acoes = acao_head->get_num_acoes();
                item_consulta itens[num_acoes];
                Acao *buffer_acao = acao_head;
                for (int i = 0; i < num_acoes; i++)
                {
                    itens[i].acao = buffer_acao;
                    buffer_acao = buffer_acao->get_prox_acao();
                }
                if (!ordenacao_global(itens, num_acoes, w, metricas, num_metricas, pesos))
                {
                    return -1; // Houve algum erro ao realizar a ordenacao global das acoes
                }

                Cliente *cliente_especificado = cliente_head;
                while (cliente_especificado->get_identificador() != id_cliente && cliente_especificado->get_prox_cliente() != nullptr)
                {
                    cliente_especificado = cliente_especificado->get_prox_cliente();
                }
                if (cliente_especificado == nullptr)
                {
                    return -1; // ID de cliente informado nao corresponde a nenhum cliente cadastrado
                }
                if (cliente_especificado->get_num_acoes() == 0)
                {
                    continue;
                }

                int indice_itens_cliente[cliente_especificado->get_num_acoes()];
                int iterador_indice_itens_cliente = 0;
                for (int i = 0; i < num_acoes; i++)
                {
                    for (int z = 0; z < cliente_especificado->get_size_vet_acoes(); z++)
                    {
                        if (itens[i].acao->get_identificador() == cliente_especificado->get_acoes()[z])
                        {
                            indice_itens_cliente[iterador_indice_itens_cliente] = i;
                            iterador_indice_itens_cliente++;
                            break;
                        }
                    }
                }
                if (n > cliente_especificado->get_num_acoes())
                {
                    for (int j = 0; j < cliente_especificado->get_num_acoes(); j++)
                    {
                        saida << "R " << id_consulta << " M " << j << " " << itens[indice_itens_cliente[j]].acao->get_identificador() << " " << itens[indice_itens_cliente[j]].valor_parical << endl;
                    }

                    for (int z = 0; z < num_acoes; z++)
                    {
                        itens[z].valor_total *= -1; // Inversao das posicoes dos itens de consulta para reordenacao de piores para melhores
                    }

                    ordenacao_global(itens, num_acoes, 0, nullptr, 0, nullptr);

                    iterador_indice_itens_cliente = 0;

                    for (int i = 0; i < num_acoes; i++)
                    {
                        for (int z = 0; z < cliente_especificado->get_size_vet_acoes(); z++)
                        {
                            if (itens[i].acao->get_identificador() == cliente_especificado->get_acoes()[z])
                            {
                                indice_itens_cliente[iterador_indice_itens_cliente] = i;
                                iterador_indice_itens_cliente++;
                                break;
                            }
                        }
                    }

                    for (int j = 0; j < cliente_especificado->get_num_acoes(); j++)
                    {
                        saida << "R " << id_consulta << " P " << j << " " << itens[indice_itens_cliente[j]].acao->get_identificador() << " " << (itens[indice_itens_cliente[j]].valor_parical) * -1 << endl;
                    }
                }
                else
                {
                    for (int j = 0; j < n; j++)
                    {
                        saida << "R " << id_consulta << " M " << j << " " << itens[indice_itens_cliente[j]].acao->get_identificador() << " " << itens[indice_itens_cliente[j]].valor_parical << endl;
                    }

                    for (int z = 0; z < num_acoes; z++)
                    {
                        itens[z].valor_total *= -1; // Inversao das posicoes dos itens de consulta para reordenacao de piores para melhores
                    }

                    ordenacao_global(itens, num_acoes, 0, nullptr, 0, nullptr);

                    iterador_indice_itens_cliente = 0;

                    for (int i = 0; i < num_acoes; i++)
                    {
                        for (int z = 0; z < cliente_especificado->get_size_vet_acoes(); z++)
                        {
                            if (itens[i].acao->get_identificador() == cliente_especificado->get_acoes()[z])
                            {
                                indice_itens_cliente[iterador_indice_itens_cliente] = i;
                                iterador_indice_itens_cliente++;
                                break;
                            }
                        }
                    }

                    for (int j = 0; j < n; j++)
                    {
                        saida << "R " << id_consulta << " P " << j << " " << itens[indice_itens_cliente[j]].acao->get_identificador() << " " << (itens[indice_itens_cliente[j]].valor_parical) * -1 << endl;
                    }
                }
            }
        }
    }

    auto end = std::chrono::steady_clock::now();

    auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(end-start);

    cout<<"Runtime: "<<diff.count()<<" ms"<<endl;

    // DESALOCACAO DE MEMORIA DO HEAP

    Acao *buffer = acao_head;
    while (buffer != nullptr)
    {
        Acao *buffer2 = buffer;
        buffer = buffer->get_prox_acao();
        delete buffer2;
    }
    delete buffer;

    Cliente *buffer_cliente = cliente_head;
    while (buffer != nullptr)
    {
        Cliente *buffer2 = buffer_cliente;
        buffer_cliente = buffer_cliente->get_prox_cliente();
        delete buffer2;
    }
    delete buffer_cliente;

    return 0;
}