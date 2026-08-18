#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 2e5 + 10;

//Guarda a duração e o prazo (nessa ordem)
pair<int,int> tarefas[MAXN];

bool cmp(pair<int,int> a, pair<int,int> b)
{
    return a.second < b.second;
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;

    for(int i = 0; i < n; i++)
    {
        int duracao, prazo; cin >> duracao >> prazo;

        tarefas[i] = {duracao, prazo};
    }

    sort(tarefas, tarefas + n);

    int recompensa = 0;
    int tempo = 0;

    for(int i = 0; i < n; i++)
    {
        tempo += tarefas[i].first;
        recompensa += tarefas[i].second - tempo;
    }

    cout << recompensa;
}
