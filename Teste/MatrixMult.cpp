#include <iostream>

using namespace std;

bool normatizar_matriz(int matriz[20][20], int linhas, int colunas)
{
    try
    {
        for (int l = 0; l < linhas; l++)
        {
            float fator_divisor = 1;
            for (int c = 0; c < colunas; c++)
            {
                while (matriz[l][c] == 0)
                {
                    if (c < colunas - 1)
                    {
                        c++;
                    }
                }
                if (matriz[l][c] == 0)
                    break;

                fator_divisor = 1 / matriz[l][c];
                for (int col_it = c; col_it < colunas; col_it++)
                {
                    matriz[l][col_it] /= fator_divisor;
                }
            }
        }
    }
    catch (...)
    {
        cout << "Erro na normatização da matriz" << endl;
        return false;
    }
}

void print_matriz(int matriz[20][20], int linhas, int colunas)
{
    for (int l = 0; l < linhas; l++)
    {
        for (int c = 0; c < colunas; c++)
        {
            cout << matriz[l][c] << ' ';
        }
        cout << endl;
    }
}

int main()
{

    int linhas, colunas;
    bool matriz_inserida = false;
    int matriz[linhas][colunas];

    while (!matriz_inserida)
    {
        cout << "Colunas: ";
        cin >> colunas;
        cout << "Linhas: ";
        cin >> linhas;

        for (int l = 0; l < linhas; l++)
        {
            for (int c = 0; c < colunas; c++)
            {
                cin >> matriz[l][c];
            }
        }

        cout << "Matriz inserida: " << endl;
        print_matriz(matriz, linhas, colunas);
        cout << "Essa matriz está correta?" << endl << "Reponda com S ou N" << endl;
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

    // Confirmação que matriz está corretamente inserida completa

    normatizar_matriz(matriz, linhas, colunas);
    print_matriz(matriz, linhas, colunas);

    return 0;
}