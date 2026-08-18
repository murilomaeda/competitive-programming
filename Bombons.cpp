#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;

const int MAXN = 110;
//Guarda p_ij
int grid[MAXN][MAXN];

//Guarda as distâncias para a casa inicial
int dist[MAXN][MAXN];

//Vetores para fazer o truque DiDj
int di[4] = {1,-1,0,0}, dj[4] = {0,0,1,-1};

int L,C,D;

//Checa se a célula (i,j) está dentro do Reino e se ela possui ou não monstro
bool ehValido(int i, int j)
{
    if(i < 1 || j < 1 || i > L || j > C) return false;

    if(grid[i][j] == -1) return false;

    return true;
}

//Algoritmo de djikstra
void djikstra(int iniI, int iniJ)
{

    set<pair<int,pair<int,int>>> s;

    //Inicializa dist e o set
    for(int i = 1; i <= L; i++)
    {
        for(int j = 1; j <= C; j++)
        {
            dist[i][j] = INF;

            if(i == iniI && j == iniJ)
                dist[i][j] = 0;

            s.insert({dist[i][j],{i,j}});
        }
    }

    while(!s.empty())
    {
        //(curI,curJ) é a célula com menor distância no set
        int curI = (*s.begin()).second.first, curJ = (*s.begin()).second.second;

        //w é o peso das arestas de (curI,curJ) para os seus vizinhos
        int w = grid[curI][curJ];
        s.erase(s.begin());

        for(int k = 0; k < 4; k++)
        {
            //(vizI,vizJ) é uma vizinha de (curI,curJ)
            int vizI = curI + di[k], vizJ = curJ + dj[k];

            //Checa se o vizinho é válido
            if(!ehValido(vizI,vizJ)) continue;

            //Tenta melhorar a resposta dele
            if(dist[vizI][vizJ] > dist[curI][curJ] + w)
            {
                s.erase({dist[vizI][vizJ],{vizI,vizJ}});
                dist[vizI][vizJ] = dist[curI][curJ] + w;
                s.insert({dist[vizI][vizJ],{vizI,vizJ}});
            }
        }
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> L >> C >> D;

    for(int i = 1; i <= L; i++)
    {
        for(int j = 1; j <= C; j++)
        {
            cin >> grid[i][j];
        }
    }

    int iniI, iniJ, fimI, fimJ;
    cin >> iniI >> iniJ >> fimI >> fimJ;

    djikstra(iniI,iniJ);

    //Calcula o valor máximo de W
    int W = (D/dist[fimI][fimJ]);

    cout << W << "\n";
}
