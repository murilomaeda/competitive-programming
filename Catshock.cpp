#include<bits/stdc++.h>
#define int long long
using namespace std;
 
const int MAXN = 2e5 + 10;
vector<int> grafo[MAXN];
int pai[MAXN], prof[MAXN], grau[MAXN];
void dfs(int v, int p, int pr)
{
    pai[v] = p;
    prof[v] = pr;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;
        dfs(viz,v,pr+1);
    }
}

void solve()
{
    int N; cin >> N;

    for(int i = 1; i <= N; i++)
    {
        grafo[i].clear();
        pai[i] = 0;
        prof[i] = 0;
        grau[i] = 0;
    }

    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs(1,1,0);
    queue<int> folhas[2];
    for(int i = 1; i <= N; i++)
    {
        if(grafo[i].size() == 1 and i != N)
        {
            folhas[prof[i]%2].push(i);
        }
        grau[i] = grafo[i].size();
    }

    int k = 1;
    vector<pair<int,int>> resp;
    while(!folhas[0].empty() or !folhas[1].empty())
    {
        if(folhas[k%2].empty())
        {
            resp.push_back({1,0});
            k++;
        }
        int cur = folhas[k%2].front();
        folhas[k%2].pop();

        if(cur == N) continue;

        for(int viz : grafo[cur])
        {
            grau[viz]--;
            if(grau[viz] == 1 and viz != N) folhas[(k%2)^1].push(viz);
        }
        resp.push_back({2,cur});
        resp.push_back({1,0});
        k++;
    }

    cout << resp.size() << "\n";
    for(auto [a,b] : resp)
    {
        if(a == 1) cout << "1\n";
        else cout << a << " " << b << "\n";
    }
 }

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
