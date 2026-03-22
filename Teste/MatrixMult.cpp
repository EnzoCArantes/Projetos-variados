#include <iostream>

using namespace std;

bool normatizar_matriz(float *matriz, int linhas, int colunas)
{
    if (linhas <= 0 || colunas <= 0)
    {
        cout << "Matrix has invalid size" << endl;
        return false;
    }
    try
    {
        for (int l = 0; l < linhas; l++)
        {
            float fator_divisor = 1;
            for (int c = 0; c < colunas; c++)
            {
                while (matriz[l * colunas + c] == 0)
                {
                    if (c < colunas - 1)
                    {
                        c++;
                    }
                    else
                    {
                        break;
                    }
                }
                if (matriz[l * colunas + c] == 0)
                    break;

                fator_divisor = 1 / matriz[l * colunas + c];
                for (int col_it = c; col_it < colunas; col_it++)
                {
                    matriz[l * colunas + col_it] *= fator_divisor;
                }
                break;
            }
        }
        return true;
    }
    catch (...)
    {
        cout << "Erro na normatização da matriz" << endl;
        return false;
    }
}

void print_matriz(float *matriz, int linhas, int colunas)
{
    if(linhas <= 0 || colunas <= 0){
        cout<<"Matrix has invalid size"<<endl;
    }
    for (int l = 0; l < linhas; l++)
    {
        for (int c = 0; c < colunas; c++)
        {
            cout << matriz[l * colunas + c] << ' ';
        }
        cout << endl;
    }
}



int main()
{

    int linhas = -1, colunas = -1;
    bool matriz_inserida = true;
    float *matriz;
    string comando;

    cout << "Digite seu comando:" << endl;
    while (cin >> comando)
    {
        if (comando == "Reescrever")
        {
            matriz_inserida = false;
            while (!matriz_inserida)
            {
                cout << "Colunas: ";
                cin >> colunas;
                cout << "Linhas: ";
                cin >> linhas;

                float *buffer = new float[colunas * linhas];
                matriz = buffer;

                for (int l = 0; l < linhas; l++)
                {
                    for (int c = 0; c < colunas; c++)
                    {
                        cin >> matriz[l * colunas + c];
                    }
                }

                cout << "Matriz inserida: " << endl;
                print_matriz(matriz, linhas, colunas);
                cout << "Essa matriz está correta?" << endl
                     << "Reponda com S ou N" << endl;
                string resposta;

                while (cin >> resposta)
                {
                    if (resposta == "S")
                    {
                        matriz_inserida = true;
                        break;
                    }
                    else if (resposta == "N")
                    {
                        matriz_inserida = false;
                        break;
                    }
                    else
                    {
                        cout << "Reponda com S ou N" << endl;
                    }
                }
            }
        }
        else if (comando == "Normalizar")
        {
            normatizar_matriz(matriz, linhas, colunas);
        }
        else if (comando == "Print")
        {
            print_matriz(matriz, linhas, colunas);
        }


        else if(comando == "Exit"){
            cout<<"Volte sempre!"<<endl;
            exit(0);
        }
        cout << "~-________________-~"<<endl<<"Digite seu comando:" << endl;
    }

    // Confirmação que matriz está corretamente inserida completa

    delete matriz;
    return 0;
}