#include <bits/stdc++.h>

using namespace std;

typedef vector<vector<int>> Lista;
typedef vector<vector<pair<int,double>>> LP;
typedef vector<vector<int>> Matriz;
typedef vector<vector<double>> MP;

// Funções de Leitura (Sobrecarga)

void leituraGrafo(Lista &G, int m)
{
    int a, b;
    while (m--)
    {
        cin >> a >> b;
        G[a].push_back(b);
        G[b].push_back(a);
    }
}

void leituraGrafo(LP &G, int m)
{
    int a, b;
    double c;
    while (m--)
    {
        cin >> a >> b >> c;
        G[a].push_back(make_pair(b, c));
    }
}

void leituraGrafo(Matriz &G, int m)
{
    int a, b;
    while (m--)
    {
        cin >> a >> b;
        G[a][b] = 1;
        G[b][a] = 1;
    }
}

void leituraGrafo(MP &G, int m)
{
    int a, b;
    double c;
    while (m--)
    {
        cin >> a >> b >> c;
        G[a][b] = c;
    }
}

// Funções de Viabilidade (Sobrecarga)

bool isViable(int j, const Lista &G, const vector<int> &C_k)
{
    for (int v_cor : C_k)
    {
        for (int neighbor : G[j])
        {
            if (neighbor == v_cor) return false;
        }
    }
    return true;
}

bool isViable(int j, const LP &G, const vector<int> &C_k)
{
    for (int v_cor : C_k)
    {
        for (const auto &edge : G[j])
        {
            if (edge.first == v_cor) return false;
        }
    }
    return true;
}

bool isViable(int j, const Matriz &G, const vector<int> &C_k)
{
    for (int v_cor : C_k)
    {
        if (G[j][v_cor] == 1) return false;
    }
    return true;
}

bool isViable(int j, const MP &G, const vector<int> &C_k)
{
    for (int v_cor : C_k)
    {
        if (G[j][v_cor] > 0) return false;
    }
    return true;
}

// Algoritmo Campello e Maculan (Template Genérico)

template <typename GType>
vector<vector<int>> coloracaoCampelloMaculan(const GType &G, int n)
{
    vector<vector<int>> C(n);

    C[0].push_back(0); 

    for (int j = 1; j < n; j++)
    {
        int k = 0;
        while (k < n)
        {
            if (isViable(j, G, C[k]))
            {
                break;
            }
            k++;
        }
        
        C[k].push_back(j);
    }

    vector<vector<int>> resultado;
    for (const auto &classe : C)
    {
        if (!classe.empty())
        {
            resultado.push_back(classe);
        }
    }
    return resultado;
}

// Funções de Escrita (Sobrecarga)

void escritaGrafo(const Lista &G)
{
    int n = G.size();
    cout << "Lista de Adjacência:" << endl;
    for (int u = 0; u < n; u++)
    {
        cout << u << ": ";
        for (auto v : G[u])
        {
            cout << v << " ";
        }
        cout << endl;
    }
}

void escritaGrafo(const LP &G)
{
    int n = G.size();
    cout << "Lista de Adjacência Ponderada:" << endl;
    for (int u = 0; u < n; u++)
    {
        cout << u << ": ";
        for (auto v : G[u])
        {
            cout << "[(" << u << "," << v.first << ") w: " << v.second << "] ";
        }
        cout << endl;
    }
}

void escritaGrafo(const Matriz &G)
{
    int n = G.size();
    cout << "Matriz de Adjacência:" << endl;
    cout << "   ";
    for (int u = 0; u < n; u++)
    {
        cout << u << " ";
    }
    cout << endl;
    for (int u = 0; u < n; u++)
    {
        cout << u << ": ";
        for (int v = 0; v < n; v++)
        {
            cout << G[u][v] << " ";
        }
        cout << endl;
    }
}

void escritaGrafo(const MP &G)
{
    int n = G.size();
    cout << "Matriz de Adjacência Ponderada:" << endl;
    cout << "   ";
    for (int u = 0; u < n; u++)
    {
        printf("%4d ",u);
    }
    cout << endl;
    for (int u = 0; u < n; u++)
    {
        cout << u << ": ";
        for (int v = 0; v < n; v++)
        {
            printf("%0.2lf ",G[u][v]);
        }
        cout << endl;
    }
}

// Função Principal (Exemplo de Uso da Lista)

int main()
{
    int n, m;
    if (!(cin >> n >> m)) return 0;
    
    // Estrutura escolhida: Lista (GrafoLista.cpp)
    Lista Grafo;
    Grafo.assign(n, vector<int>());
    
    leituraGrafo(Grafo, m);

    escritaGrafo(Grafo);
    cout << "Total Vértices: " << n << endl;
    cout << "Total Arestas: " << m << endl;

    vector<vector<int>> cores = coloracaoCampelloMaculan(Grafo, n);

    cout << "Resultado da Coloração (Campello e Maculan, 1994):" << endl;
    int cores_usadas = cores.size();
    
    for (int i = 0; i < cores_usadas; i++)
    {
        cout << "Cor " << i + 1 << " (C" << i + 1 << "): ";
        for (int vertice : cores[i])
        {
            cout << vertice << " ";
        }
        cout << endl;
    }
    
    cout << "Número Cromático (Estimado): " << cores_usadas << endl;

    return 0;
}
