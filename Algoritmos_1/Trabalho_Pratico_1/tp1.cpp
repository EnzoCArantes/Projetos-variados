#include <iostream>
using namespace std;

class Vertice;
struct L_E_Vertice{
    L_E_Vertice* prox;
    Vertice* vertice;
};

class Vertice{
private:
    int id, t_abertura, t_fechamento;
    char cor;
    L_E_Vertice* vizinhanca_head,* vizinhanca_tail;
    Vertice* pai;
public:
    static int num_vertices;
    int get_id() const;
    int get_t_abertura() const;
    int get_t_fechamento() const;
    char get_cor() const;
    L_E_Vertice* get_vizinhanca() const;
    Vertice* get_pai() const;

    void set_t_abertura(int tempo);
    void set_t_fechamento(int tempo);
    void set_cor(char cor);
    void add_vizinho(Vertice* vizinho);
    void set_pai(Vertice* pai);

    Vertice();
    ~Vertice();
};

Vertice::Vertice():t_abertura(-1), t_fechamento(-1), cor('b'), vizinhanca_head(nullptr), vizinhanca_tail(nullptr), pai(nullptr){
    num_vertices++;
    id = num_vertices;
}
Vertice::~Vertice(){
    L_E_Vertice* iterador_vizinhanca = vizinhanca_head;
    while(iterador_vizinhanca != nullptr){
        L_E_Vertice* iterador_buffer = iterador_vizinhanca;
        iterador_vizinhanca = iterador_vizinhanca->prox;
        delete iterador_buffer;
    }
}

int Vertice::get_id() const{
    return id;
}
int Vertice::get_t_abertura() const{
    return t_abertura;
}
int Vertice::get_t_fechamento() const{
    return t_fechamento;
}
char Vertice::get_cor() const{
    return cor;
}
L_E_Vertice* Vertice::get_vizinhanca() const{
    return vizinhanca_head;
}
Vertice* Vertice::get_pai() const{
    return pai;
}
void Vertice::set_t_abertura(int tempo){
    if(tempo < -1){
        std::cout<<"Erro: Tempo < -1 - Vertice::set_t_abertura"<<std::endl;
        return;
    }
    t_abertura = tempo;
}
void Vertice::set_t_fechamento(int tempo){
    if(tempo < -1){
        std::cout<<"Erro: Tempo < -1 - Vertice::set_t_fechamento"<<std::endl;
        return;
    }
    t_fechamento = tempo;
}
void Vertice::set_cor(char cor){
    if((cor != 'b') && (cor != 'c') && (cor != 'p') && (cor != 'M')){
        std::cout<<"Erro: Cor invalida - Vertice::set_cor"<<std::endl;
        return;
    }
    this->cor = cor;
}
void Vertice::add_vizinho(Vertice* vizinho){
    if(vizinho == nullptr){
        std::cout<<"Erro: Vizinho nullptr - Vertice::add_vizinho"<<std::endl;
        return;
    }
    L_E_Vertice* buffer = new L_E_Vertice;
    if(vizinhanca_head == nullptr){
        vizinhanca_head = buffer;
        vizinhanca_tail = buffer;
        buffer->vertice = vizinho;
        buffer->prox = nullptr;
    }
    else{
        vizinhanca_tail->prox = buffer;
        vizinhanca_tail = buffer;
        buffer->vertice = vizinho;
        buffer->prox = nullptr;
    }
}
void Vertice::set_pai(Vertice* pai){
    /*
    if(pai == nullptr){
        std::cout<<"Erro: Pai nullptr - Vertice::set_pai"<<std::endl;
        return; 
    }
    */
    //Nao tem como identificar se essa operacao e feita por DFS_init ou outra funcao (Pelo menos do jeito que esta escrita agora)
    this->pai = pai;
}

struct Tupla_distancia{
    int mais_distante = 0, quant_descendentes = 1;
};

void DFS_init(Vertice* atual){
    if(atual == nullptr){
        std::cout<<"Erro: Vertice nullptr - DFS_init"<<std::endl;
        return;
    }
    if(atual->get_cor() == 'M'){
        return;
    }
    L_E_Vertice* iterador_vizinhanca = atual->get_vizinhanca();

    atual->set_cor('M');
    while(iterador_vizinhanca != nullptr){
        DFS_init(iterador_vizinhanca->vertice);
        iterador_vizinhanca = iterador_vizinhanca->prox;
    }
    atual->set_cor('b');
    atual->set_pai(nullptr);
    atual->set_t_abertura(-1);
    atual->set_t_fechamento(-1); 
}

Tupla_distancia DFS(Vertice* atual,int &tempo, int distancia, int &dist_maxima, Vertice* &vertice_distante){
    if(atual == nullptr){
        std::cout<<"Erro: Vertice nullptr - DFS"<<std::endl;
        Tupla_distancia buffer;
        return buffer;
    }
    if(atual->get_cor() != 'b'){
        Tupla_distancia buffer;
        buffer.mais_distante = -1; //-1 E INTERPRETADO COMO 'ESSE VERTICE NAO ESTAVA BRANCO'
        return buffer;
    }
    tempo++;
    atual->set_t_abertura(tempo);

    Tupla_distancia tupla;

    L_E_Vertice* iterador_vizinhanca = atual->get_vizinhanca();

    atual->set_cor('c');

    while(iterador_vizinhanca != nullptr){
        Tupla_distancia retorno = DFS(iterador_vizinhanca->vertice, tempo, distancia+1, dist_maxima, vertice_distante);
        if(retorno.mais_distante > 0){ //Vertice nao era nullptr e estava branco
            iterador_vizinhanca->vertice->set_pai(atual);
        }
        if(retorno.mais_distante > tupla.mais_distante){
            tupla.mais_distante = retorno.mais_distante;
            tupla.quant_descendentes = retorno.quant_descendentes;
        }
        else if(retorno.mais_distante == tupla.mais_distante){
            tupla.quant_descendentes += retorno.quant_descendentes;
        }
        iterador_vizinhanca = iterador_vizinhanca->prox;
    }

    atual->set_cor('p');
    tempo++;
    atual->set_t_fechamento(tempo);

    if(distancia > dist_maxima){
        dist_maxima = distancia;
        vertice_distante = atual;
    }

    tupla.mais_distante++;
    return tupla;
}

struct L_E_Tupla{
    L_E_Tupla* prox = nullptr;
    Tupla_distancia* tupla = nullptr;
};

int Calcular_Caminhos(Vertice* meio){
    if(meio == nullptr){
        std::cout<<"Erro: Meio nullptr - Calcular_caminhos"<<std::endl;
        return -1;
    }

    L_E_Vertice* iterador_vizinhanca = meio->get_vizinhanca();

    int maior_dist = -1, descend_maior_dist = 0, filhos_maior_dist = 0;
    int snd_maior_dist = -1, descend_snd_maior_dist = 0;
    
    int tempo = 0, dist_maxima = 0;
    Vertice* vertice_buffer = nullptr;
    Tupla_distancia buffer;
    L_E_Tupla lista_tuplas,* lista_tuplas_tail = &lista_tuplas;

    meio->set_cor('c');

    while(iterador_vizinhanca != nullptr){
        tempo = 0;
        buffer = DFS(iterador_vizinhanca->vertice, tempo, 0, dist_maxima, vertice_buffer);
        
        if(buffer.mais_distante > maior_dist){
            snd_maior_dist = maior_dist;
            descend_snd_maior_dist = descend_maior_dist;

            filhos_maior_dist = 1;

            maior_dist = buffer.mais_distante;
            descend_maior_dist = buffer.quant_descendentes;
        }
        else if(buffer.mais_distante == maior_dist){
            descend_maior_dist += buffer.quant_descendentes;
            filhos_maior_dist ++;
        }
        else if(buffer.mais_distante == snd_maior_dist){
            descend_snd_maior_dist += buffer.quant_descendentes;
        }

        Tupla_distancia* buffer_curto = new Tupla_distancia;
        buffer_curto->mais_distante = buffer.mais_distante;
        buffer_curto->quant_descendentes = buffer.quant_descendentes;

        lista_tuplas_tail->prox = new L_E_Tupla;
        lista_tuplas_tail = lista_tuplas_tail->prox;
        lista_tuplas_tail->tupla = buffer_curto;

        iterador_vizinhanca = iterador_vizinhanca->prox;
    }

    meio->set_cor('p');

    if(filhos_maior_dist == 1){
        L_E_Tupla* iterador_lista = lista_tuplas.prox;
        while(iterador_lista != nullptr){
            L_E_Tupla* buffer_iterador = iterador_lista;
            iterador_lista = iterador_lista->prox;
            delete buffer_iterador->tupla;
            delete buffer_iterador;
        }
        return (descend_maior_dist)*(descend_snd_maior_dist);
    }
    else{
        int resultado = 0;
        L_E_Tupla* iterador_lista = lista_tuplas.prox;
        while(iterador_lista != nullptr){
            if(iterador_lista->tupla->mais_distante == maior_dist){
                descend_maior_dist -= iterador_lista->tupla->quant_descendentes;
                resultado += descend_maior_dist * (iterador_lista->tupla->quant_descendentes);
            }
            L_E_Tupla* buffer_iterador = iterador_lista;
            iterador_lista = iterador_lista->prox;
            delete buffer_iterador->tupla;
            delete buffer_iterador;
        }
        return resultado;
    }
}

using namespace std;

int Vertice::num_vertices = 0;

int main(){
    int total_vertices = 0;
    scanf("%i", &total_vertices);
    Vertice* vertices = new Vertice[total_vertices];
    for(int i=1; i<total_vertices; i++){
        int vert1 = 0, vert2 = 0;
        scanf("%i %i", &vert1, &vert2);
        vertices[vert1-1].add_vizinho(&(vertices[vert2-1]));
        vertices[vert2-1].add_vizinho(&(vertices[vert1-1]));
    }

    //LEITURA DOS DADOS COMPLETA

    Vertice* ponta1;
    int tempo = 0, dist_maxima = 0;
    DFS(vertices, tempo, 0, dist_maxima, ponta1);
    DFS_init(vertices);

    //Encontrou um dos vertices 'da ponta'

    Vertice* ponta2;
    tempo = 0;
    dist_maxima = 0;
    DFS(ponta1, tempo, 0, dist_maxima, ponta2);

    //Encontrou um outro vertice 'da ponta'


    if(dist_maxima%2){ //Existem 2 vertices 'do meio'
        Vertice* meio_1 = ponta2,* meio_2;
        for(int i=0; i<(dist_maxima/2); i++){
            meio_1 = meio_1->get_pai();
        }
        meio_2 = meio_1->get_pai();
        //meio_1 e meio_2 agora apontam para os vertices 'centrais' do grafo
        DFS_init(vertices);
        int opcao_1 = Calcular_Caminhos(meio_1);
        DFS_init(vertices);
        int opcao_2 = Calcular_Caminhos(meio_2);
        if(opcao_1 > opcao_2){
            printf("%i\n%i\n",(dist_maxima+1), opcao_1);
        }
        else{
            printf("%i\n%i\n",(dist_maxima+1), opcao_2);
        }
    }
    else{ //Existe so 1 vertice 'do meio'
        Vertice* meio = ponta2;
        for(int i=0; i<(dist_maxima/2); i++){
            meio = meio->get_pai();
        }
        //meio agora aponta para o vertice 'central' do grafo
        DFS_init(vertices);
        int caminhos_diferentes = Calcular_Caminhos(meio);
        printf("%i\n%i\n", (dist_maxima+1), caminhos_diferentes);
    }

    delete[] vertices;

    return 0;
}