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
    //ifstream arquivo("/home/enzo/Desktop/in_teste.txt");
    ifstream arquivo("/home/enzo/Desktop/stress_test.txt");
    ofstream saida("/home/enzo/Desktop/output.txt");
    if(!arquivo.is_open()){
        cout<<"Arquivo nao pode ser aberto"<<endl;
        return -1;
    }


    string comando;
    Acao *acao_head = nullptr, *acao_tail = nullptr;
    Cliente *cliente_head = nullptr, *cliente_tail = nullptr;

    int w = -1;

    bool metricas_possiveis[4]{false};

    bool metricas_inseridas = false;
    bool acoes_inseridas = false;
    bool clientes_inseridos = false;

    item_consulta **metricas_ordenadas;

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
                    continue;
                }

                if (acao_head == nullptr)
                {
                    acao_head = new Acao(identificador, w);
                    acao_tail = acao_head;
                }
                else
                {
                    acao_tail->set_prox_acao(new Acao(identificador, w));
                    acao_tail = acao_tail->get_prox_acao();
                }
                arquivo >> comando;
            }
            acoes_inseridas = true;
            metricas_ordenadas = new item_consulta* [4];
            for (int i = 0; i < 4; i++)
            {
                if (metricas_possiveis[i])
                {
                    metricas_ordenadas[i] = new item_consulta[acao_head->get_num_acoes()];
                    Acao *buffer = acao_head;
                    for (int j = 0; j < acao_head->get_num_acoes(); j++)
                    {
                        metricas_ordenadas[i][j].acao = buffer;
                        buffer->set_item_consulta(&metricas_ordenadas[i][j], i);
                        buffer = buffer->get_prox_acao();
                    }
                }
            }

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
                    continue;
                }

                if (cliente_head == nullptr)
                {
                    cliente_head = new Cliente(identificador);
                    cliente_tail = cliente_head;
                }
                else
                {
                    cliente_tail->set_prox_cliente(new Cliente(identificador));
                    cliente_tail = cliente_tail->get_prox_cliente();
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
                continue;
            }
            else if (comando == "P")
            {
                int identificador;
                float preco;
                arquivo >> identificador >> preco;
                if (identificador < 0 || preco < 0)
                {
                    saida<<"Valor(es) informado(s) invalido(s)."<<endl;
                    continue;
                }
                Acao *buffer = acao_head;
                float pre_RET, pre_AVG, pre_STAB, pre_CONS;
                while (buffer->get_identificador() != identificador && buffer->get_prox_acao() != nullptr)
                {
                    buffer = buffer->get_prox_acao();
                }
                if (buffer == nullptr)
                {
                    saida << "Identificador inserido nao corresponde a nenhuma acao cadastrada. Identificador inserido: " << identificador << endl;
                    continue;
                }
                else
                {
                    pre_RET = RET(buffer, buffer->get_size_historico());
                    pre_AVG = AVGRET(buffer, buffer->get_size_historico());
                    pre_STAB = STAB(buffer, buffer->get_size_historico());
                    pre_CONS = CONS(buffer, buffer->get_size_historico());
                    buffer->cotacao(preco);
                }
                if (metricas_possiveis[0])
                {
                    float pos_RET = RET(buffer, buffer->get_size_historico());
                    if (pre_RET != pos_RET)
                    {
                        buffer->get_item_consulta(0)->valor_parical = pos_RET;
                        ordenacao_metrica(metricas_ordenadas[0], buffer->get_num_acoes(), 0);
                    }
                }
                if (metricas_possiveis[1])
                {
                    float pos_AVG = AVGRET(buffer, buffer->get_size_historico());
                    if (pre_AVG != pos_AVG)
                    {
                        buffer->get_item_consulta(1)->valor_parical = pos_AVG;
                        ordenacao_metrica(metricas_ordenadas[1], buffer->get_num_acoes(), 1);
                    }
                }
                if (metricas_possiveis[2])
                {
                    float pos_STAB = STAB(buffer, buffer->get_size_historico());
                    if (pre_STAB != pos_STAB)
                    {
                        buffer->get_item_consulta(2)->valor_parical = pos_STAB;
                        ordenacao_metrica(metricas_ordenadas[2], buffer->get_num_acoes(), 2);
                    }
                }
                if (metricas_possiveis[3])
                {
                    float pos_CONS = CONS(buffer, buffer->get_size_historico());
                    if (pre_CONS != pos_CONS)
                    {
                        buffer->get_item_consulta(3)->valor_parical = pos_CONS;
                        ordenacao_metrica(metricas_ordenadas[3], buffer->get_num_acoes(), 3);
                    }
                }
            }
            else if (comando == "B")
            {
                int ident_cliente, ident_acao;
                arquivo >> ident_cliente >> ident_acao;
                if (ident_cliente < 0 || ident_acao < 0)
                {
                    saida<<"Valor(es) informado(s) invalido(s)."<<endl;
                    continue;
                }
                Cliente *cliente = cliente_head;
                Acao *acao = acao_head;
                while (cliente->get_identificador() != ident_cliente && cliente->get_prox_cliente() != nullptr)
                {
                    cliente = cliente->get_prox_cliente();
                }
                if (cliente == nullptr)
                {
                    saida << "Identificador inserido nao corresponde a nenhuma cliente cadastrado. Identificador inserido: " << ident_cliente << endl;
                    continue;
                }
                while (acao->get_identificador() != ident_acao && acao->get_prox_acao() != nullptr)
                {
                    acao = acao->get_prox_acao();
                }
                if (acao == nullptr)
                {
                    saida << "Identificador inserido nao corresponde a nenhuma acao cadastrada. Identificador inserido: " << ident_acao << endl;
                    continue;
                }

                cliente->add_acao(acao->get_identificador());
            }
            else if (comando == "V")
            {
                int ident_cliente, ident_acao;
                arquivo >> ident_cliente >> ident_acao;
                if (ident_cliente < 0 || ident_acao < 0)
                {
                    saida<<"Valor(es) informado(s) invalido(s)."<<endl;
                    continue;
                }
                Cliente *cliente = cliente_head;
                Acao *acao = acao_head;
                while (cliente->get_identificador() != ident_cliente && cliente->get_prox_cliente() != nullptr)
                {
                    cliente = cliente->get_prox_cliente();
                }
                if (cliente == nullptr)
                {
                    saida << "Identificador inserido nao corresponde a nenhuma cliente cadastrado. Identificador inserido: " << ident_cliente << endl;
                    continue;
                }
                while (acao->get_identificador() != ident_acao && acao->get_prox_acao() != nullptr)
                {
                    acao = acao->get_prox_acao();
                }
                if (acao == nullptr)
                {
                    saida << "Identificador inserido nao corresponde a nenhuma acao cadastrada. Identificador inserido: " << ident_acao << endl;
                    continue;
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
                        num_metricas--;
                        i--;
                    }
                    else if (metricas[i] == "AVGRET" && !metricas_possiveis[1])
                    {
                        saida << "AVGRET nao e uma metrica possivel segundo as especificacoes passadas em M." << endl;
                        num_metricas--;
                        i--;
                    }
                    else if (metricas[i] == "STAB" && !metricas_possiveis[2])
                    {
                        saida << "STAB nao e uma metrica possivel segundo as especificacoes passadas em M." << endl;
                        num_metricas--;
                        i--;
                    }
                    else if (metricas[i] == "CONS" && !metricas_possiveis[3])
                    {
                        saida << "CONS nao e uma metrica possivel segundo as especificacoes passadas em M." << endl;
                        num_metricas--;
                        i--;
                    }
                }
                int num_acoes = acao_head->get_num_acoes();
                item_consulta itens[num_acoes];
                Acao *buffer_acao = acao_head;
                for (int i = 0; i < num_acoes; i++)
                {
                    itens[i].acao = buffer_acao;

                    for(int j=0; j<num_metricas; j++){
                        if(metricas[j] == "RET"){
                            itens[i].valor_total += (itens[i].acao->get_item_consulta(0)->valor_total)*pesos[j];
                        }
                        else if(metricas[j] == "AVGRET"){
                            itens[i].valor_total += (itens[i].acao->get_item_consulta(1)->valor_total)*pesos[j];
                        }
                        else if(metricas[j] == "STAB"){
                            itens[i].valor_total += (itens[i].acao->get_item_consulta(2)->valor_total)*pesos[j];
                        }
                        else if(metricas[j] == "CONS"){
                            itens[i].valor_total += (itens[i].acao->get_item_consulta(3)->valor_total)*pesos[j];
                        }
                    }

                    buffer_acao = buffer_acao->get_prox_acao();
                }
                if (!ordenacao_global(itens, num_acoes, 0, nullptr, 0, nullptr))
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
                    saida << "Identificador inserido nao corresponde a nenhuma cliente cadastrado. Identificador inserido: " << id_cliente << endl;
                    continue;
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