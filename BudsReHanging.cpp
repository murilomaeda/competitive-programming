#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 10;

vector<int> grafo[MAXN];
int pai[MAXN], folhas[MAXN], filhos[MAXN];
queue<int> buds;

void dfs(int v, int p)
{
    pai[v] = p;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;
        filhos[v]++;
        dfs(viz,v);
    }
}

void atualiza(int v)
{
    // cerr << "bonga\n";
    if(v == 1) return;

    if(filhos[v] == 0)
    {
        folhas[pai[v]]++;
        atualiza(pai[v]);
    }
    else if(filhos[v] == folhas[v])
    {
        buds.push(v);
    }
}

void solve()
{
    int N; cin >> N;


    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs(1,1);

    for(int i = 1; i <= N; i++)
    {
        if(filhos[i] == 0)
        {
            folhas[pai[i]]++;
            atualiza(pai[i]);
        }
    }

    int nbuds = 0;
    int resp = 0;
    while(!buds.empty())
    {
        // cerr << buds.size() << "\n";
        int cur = buds.front(); buds.pop();
        resp += folhas[cur];
        nbuds++;
        filhos[pai[cur]]--;
        atualiza(pai[cur]);
    }
    resp += folhas[1];

    if(folhas[1] >= nbuds)
        resp -= nbuds;
    else if(folhas[1] == 0)
    {
        resp -= nbuds - 1;
    }
    else
    {
        resp -= folhas[1];
        nbuds -= folhas[1];
        resp -= nbuds;
    }

    cout << resp << "\n";

    for(int i = 1; i <= N; i++)
    {
        grafo[i].clear();
        folhas[i] = 0;
        filhos[i] = 0;
        pai[i] = 0;
    }
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
