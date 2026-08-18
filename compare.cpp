#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 1e6 + 10;

int a[MAXN],b[MAXN];

int solve1(vector<int> E1, vector<int> E2, int N, int M)
{
    vector<int> ajustado(M + 1);

    //pré calculo o vetor ajustado
    for(int i = 1; i <= M; i++)
        ajustado[i] = E2[i] - (M - i);

    int resp = INF;
    for(int i = 1; i <= N; i++)
    {
        for(int j = M; j >= 1; j--)
        {
            //posição do i-ésimo termo de E1
            //considerando o tempo gasto apagando os elementos de E1 e E2
            int atualE1 = E1[i] + (i - 1) + (M - j);

            //posição do i-ésimo termo de E2
            //considerando o tempo gasto apagando os elementos de E1 e E2
            int atualE2 = ajustado[j] - (i - 1);

            //Checo se já posso parar de apagar elementos de E2
            if(atualE1 >= atualE2)
            {
                //Se sim, vejo se o tempo gasto nesse caso é menor que a resposta até agora
                resp = min(resp,(i - 1) + (M - j));
                break;
            }
        }
    }

    // resp = min(resp,min(N,M));
    // resp = 1;
    return resp;
}

bool Teste(int m, const vector<int> &a, const vector<int> &b)
{
    int N = a.size()-1, M = b.size()-1;
    if (m == N || m == M) return true;
    for (int i = 1; i <= m+1; i++)
        if (a[i]+m >= b[M - (m - i + 1)]-m) return true;

    return false;
}

int solve2(vector<int> a, vector<int> b, int N, int M)
{
    for (int i = 1; i <= N; i++) cin >> a[i];
    for (int i = 1; i <= M; i++) cin >> b[i];

    int ini = 0, fim = min(N, M);
    while (ini < fim)
    {
        int m = (ini + fim) >> 1;
        if (Teste(m, a, b)) fim = m;
        else ini = m+1;
    }
    return fim;
}

vector<int> getVector(int tam)
{
    vector<int> resp;
    resp.push_back(0);
    for(int i = 1; i <= tam; i++)
        resp.push_back(rand()%10 + 1);
    sort(resp.begin(),resp.end());
    return resp;
}

int main()
{
    srand(time(0));


    while(1)
    {
        int N = 10, M = 10;
        // cout << N << " " << M << "\n";

        vector<int> a = getVector(N);
        vector<int> b = getVector(M);
        cerr << "Penis\n";

        // cerr << "binga\n";
        if(solve1(a,b,N,M) != solve2(a,b,N,M))
        {
            for(int cur : a)
                cout << cur << " ";
            cout << "\n";

            for(int cur : b)
                cout << cur << " ";
            cout << "\n";
            cout << solve1(a,b,N,M) << " " << solve2(a,b,N,M) << "||\n";
        }
    }
}
