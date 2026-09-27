#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Vertice;
struct L_E_Vertice{
    L_E_Vertice* prox;
    Vertice* vertice;
    int distancia = -1;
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
    void add_vizinho(Vertice* vizinho, unsigned int distancia);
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
void Vertice::add_vizinho(Vertice* vizinho,unsigned int distancia){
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
        buffer->distancia = distancia;
    }
    else{
        vizinhanca_tail->prox = buffer;
        vizinhanca_tail = buffer;
        buffer->vertice = vizinho;
        buffer->prox = nullptr;
        buffer->distancia = distancia;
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


struct tupla_heap{
    unsigned int distancia = ((((unsigned int)(2e31))-1)<<1)+1;
    int id = -1;
};

class min_heap{
private:
    int* vetor_indices;
    tupla_heap* vetor_distancias;
    int tamanho_vetor, ocupacao_vetor;
public:
    min_heap();
    min_heap(int tamanho_vetor);

    int pop_min();
    void inserir(int id, unsigned int distancia);
    void set_distancia(int id, unsigned int distancia);

    void print_heap() const;
};

min_heap::min_heap():vetor_distancias(nullptr), vetor_indices(nullptr), tamanho_vetor(-1), ocupacao_vetor(-1){};
min_heap::min_heap(int tamanho_vetor):tamanho_vetor(tamanho_vetor), ocupacao_vetor(0){
    vetor_distancias = new tupla_heap[(2*tamanho_vetor)-1];
    vetor_indices = new int[tamanho_vetor];
}

int min_heap::pop_min(){
    if(ocupacao_vetor <= 0){
        cout<<"Erro: Tentativa de poppar valor em heap vazio - min_heap::pop_min"<<endl;
        return 0;
    }

    int retorno = vetor_distancias->id;

    vetor_indices[(vetor_distancias->id)-1] = -1; //Inutiliza memoria do indice desse no, uma vez que ele nao vai mais ser usado

    vetor_distancias->distancia = vetor_distancias[ocupacao_vetor-1].distancia;
    vetor_distancias->id = vetor_distancias[ocupacao_vetor-1].id; //Faz o 1o no ser o mais a esquerda de todos para que o heap possa ser consertado

    vetor_indices[(vetor_distancias[ocupacao_vetor-1].id)-1] = -1;
    vetor_distancias[ocupacao_vetor-1].distancia = ((((unsigned int)(2e31))-1)<<1)+1;
    vetor_distancias[ocupacao_vetor-1].id = -1;

    int indice = 0;
    while(indice < tamanho_vetor){
        int indice_esquerdo = (2*indice)+1, indice_direito = (2*indice)+2;

        if((vetor_distancias[indice].distancia > vetor_distancias[indice_esquerdo].distancia) || (vetor_distancias[indice].distancia > vetor_distancias[indice_direito].distancia)){
            //Maior que algum dos filhos, ainda tem coisa para consertar
            if(vetor_distancias[indice_esquerdo].distancia <= vetor_distancias[indice_direito].distancia){
                //Filho esquerdo e menor ou igual ao direito
                unsigned int dist_buffer;
                int id_buffer;
                dist_buffer = vetor_distancias[indice].distancia;
                id_buffer = vetor_distancias[indice].id;

                vetor_distancias[indice].distancia = vetor_distancias[indice_esquerdo].distancia;
                vetor_distancias[indice].id = vetor_distancias[indice_esquerdo].id;
                vetor_indices[(vetor_distancias[indice_esquerdo].id)-1] = indice;

                vetor_distancias[indice_esquerdo].distancia = dist_buffer;
                vetor_distancias[indice_esquerdo].id = id_buffer;
                indice = indice_esquerdo;
                continue;
            }
            else{
                //Filho direito menor que o esquerdo
                unsigned int dist_buffer;
                int id_buffer;
                dist_buffer = vetor_distancias[indice].distancia;
                id_buffer = vetor_distancias[indice].id;

                vetor_distancias[indice].distancia = vetor_distancias[indice_direito].distancia;
                vetor_distancias[indice].id = vetor_distancias[indice_direito].id;
                vetor_indices[(vetor_distancias[indice_direito].id)-1] = indice;

                vetor_distancias[indice_direito].distancia = dist_buffer;
                vetor_distancias[indice_direito].id = id_buffer;
                indice = indice_direito;
                continue;
            }
        }
        else{
            //Menor que ambos dos filhos, heap foi consertado
            break;
        }
    }
    ocupacao_vetor--;

    return retorno;
}

void min_heap::inserir(int id, unsigned int distancia){
    if(id < 0){
        cout<<"Erro: Id < 0 - min_heap::inserir"<<endl;
        return;
    }
    if(id > tamanho_vetor){
        cout<<"Erro: ID > tamanho_vetor - min_heap::inserir"<<endl;
        return;
    }
    if(ocupacao_vetor >= tamanho_vetor){
        cout<<"Erro: Vetor em ocupacao maxima - min_heap::inserir"<<endl;
        return;
    }

    vetor_distancias[ocupacao_vetor].id = id;
    vetor_distancias[ocupacao_vetor].distancia = distancia;
    
    int indice = ocupacao_vetor;
    while(indice >= 0){
        if(vetor_distancias[indice/2].distancia > distancia){
            //Sou menor que meu pai, vou trocar de lugar com ele
            vetor_distancias[indice].distancia = vetor_distancias[indice/2].distancia;
            vetor_distancias[indice].id = vetor_distancias[indice/2].id;
            vetor_indices[(vetor_distancias[indice/2].id)-1] = indice;

            vetor_distancias[indice/2].distancia = distancia;
            vetor_distancias[indice/2].id = id;

            indice = indice/2;
        }
        else{
            //Sou maior ou igual ao meu pai, heap ok
            break;
        }
    }
    vetor_indices[id-1] = indice;
    ocupacao_vetor++;
}

void min_heap::set_distancia(int id, unsigned int distancia){
    if(id < 0){
        cout<<"Erro: Id < 0 - min_heap::set_distancia"<<endl;
        return;
    }
    if(id >= tamanho_vetor){
        cout<<"Erro: ID > tamanho_vetor - min_heap::set_distancia"<<endl;
        return;
    }

    int indice = vetor_indices[id-1];
    vetor_distancias[indice].distancia = distancia;

    while(indice < tamanho_vetor){
        int indice_esquerdo = (2*indice)+1, indice_direito = (2*indice)+2;
        if((vetor_distancias[indice].distancia < vetor_distancias[indice_esquerdo].distancia) && (vetor_distancias[indice].distancia < vetor_distancias[indice_direito].distancia)){
            //Sou menor que ambos dos meus filhos, so preciso consertar para cima
            if(vetor_distancias[indice].distancia < vetor_distancias[indice/2].distancia){
                //Sou menor que meu pai
                unsigned int dist_buffer = vetor_distancias[indice].distancia;
                int id_buffer = vetor_distancias[indice].id;

                vetor_distancias[indice].distancia = vetor_distancias[indice/2].distancia;
                vetor_distancias[indice].id = vetor_distancias[indice/2].id;
                vetor_indices[(vetor_distancias[indice/2].id)-1] = indice;

                vetor_distancias[indice/2].distancia = dist_buffer;
                vetor_distancias[indice/2].id = id_buffer;

                indice = indice/2;
                continue;
            }
            else{
                //Milagre, continuei no lugar certo
                break;
            }
        }
        else{
            //Sou maior que algum dos meus filhos, so preciso consertar para baixo
            if(vetor_distancias[indice_esquerdo].distancia <= vetor_distancias[indice_direito].distancia){
                //Filho esquerdo e menor ou igual a todos
                unsigned int dist_buffer = vetor_distancias[indice].distancia;
                int id_buffer = vetor_distancias[indice].id;

                vetor_distancias[indice].distancia = vetor_distancias[indice_esquerdo].distancia;
                vetor_distancias[indice].id = vetor_distancias[indice_esquerdo].id;
                vetor_indices[(vetor_distancias[indice_esquerdo].id)-1] = indice;

                vetor_distancias[indice_esquerdo].distancia = dist_buffer;
                vetor_distancias[indice_esquerdo].id = id_buffer;
                indice = indice_esquerdo;
                continue;
            }
            else{
                //Filho direito menor que todos
                unsigned int dist_buffer = vetor_distancias[indice].distancia;
                int id_buffer = vetor_distancias[indice].id;

                vetor_distancias[indice].distancia = vetor_distancias[indice_direito].distancia;
                vetor_distancias[indice].id = vetor_distancias[indice_direito].id;
                vetor_indices[(vetor_distancias[indice_direito].id)-1] = indice;

                vetor_distancias[indice_direito].distancia = dist_buffer;
                vetor_distancias[indice_direito].id = id_buffer;
                indice = indice_direito;
                continue;
            }
        }
    }

    vetor_indices[id-1] = indice;
    
}

void min_heap::print_heap() const{
    cout<<endl<<"|| ======= ||"<<endl;
    for(int i=0; i<(tamanho_vetor*2)-1; i++){
        cout<<vetor_distancias[i].id<<" | ";
    }
    cout<<endl<<" === Distancias === "<<endl;
    for(int i=0; i<(tamanho_vetor*2)-1; i++){
        cout<<vetor_distancias[i].distancia<<" | ";
    }
    cout<<endl<<"|| ======= ||"<<endl;
}



void Dijkstra_espalhado(min_heap &Heap, unsigned int* &distancias_finais, Vertice* vertices, int quant_vertices, Vertice* vertices_iniciais, int quant_vertices_iniciais){
    if(vertices == nullptr){
        cout<<"Erro: Lista de vertices = nullptr - Dijkstra_espalhado"<<endl;
        return;
    }
    if(quant_vertices <= 0){
        cout<<"Erro: Quant de vertices no grafo invalida - Dijkstra_espalhado"<<endl;
        return;
    }
    if(vertices_iniciais == nullptr){
        cout<<"Erro: Lista de vertices iniciais = nullptr - Dijkstra_espalhado"<<endl;
        return;
    }
    if(quant_vertices_iniciais <= 0){
        cout<<"Erro: Quant de vertices iniciais no grafo invalida - Dijkstra_espalhado"<<endl;
        return;
    }

    for(int i=0; i<quant_vertices_iniciais; i++){
        Heap.set_distancia(vertices_iniciais[i].get_id(), 0);
        distancias_finais[vertices_iniciais[i].get_id()-1] = 0;
    }//Inicializa todos os vertices iniciais como cinza, alem de seus vizinhos.

    int ID_atual = 0;
    while(ID_atual = Heap.pop_min()){
        L_E_Vertice* vizinhanca = vertices[ID_atual-1].get_vizinhanca();
        while(vizinhanca != nullptr){
            if(distancias_finais[vizinhanca->vertice->get_id()-1] > (distancias_finais[ID_atual-1] + vizinhanca->distancia)){
                //Na verdade encontrei um caminho mais curto para chegar nesse vertice
                distancias_finais[vizinhanca->vertice->get_id()-1] = (distancias_finais[ID_atual-1]+vizinhanca->distancia);
                Heap.set_distancia(vizinhanca->vertice->get_id(), (distancias_finais[ID_atual-1]+vizinhanca->distancia));
            }
        }
    }
}

int Vertice::num_vertices = 0;

int main(){

    return 0;
}