#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 1e5 + 10;

int grau[MAXN];
vector<int> grafo[MAXN];
int dp[MAXN];

void dfs(int v, int p)
{
    dp[v] = 1;
    for(int viz : grafo[v])
    {
        if(viz == p)
            continue;

        dfs(viz,v);

        dp[v] += dp[viz];
    }
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    freopen("deleg.in", "r" , stdin);
    freopen("deleg.out", "w", stdout);

    int N; cin >> N;

    int mx = 0;
    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);

        grau[a]++;
        grau[b]++;

        if(grau[a] > grau[mx])
            mx = a;

        if(grau[b] > grau[mx])
            mx = b;
    }

    dfs(mx,mx);

    vector<int> v;

    for(int viz : grafo[mx])
    {
        v.push_back(dp[viz]);
    }

    sort(v.begin(),v.end());

    int ini = 0, fim = v.size() - 1;

    int resp = INF;

    while(ini < fim)
    {
        int cur = v[ini] + v[fim];

        resp = min(resp,cur);

        ini++;
        fim--;
    }

    if(ini == fim)
        resp = min(resp,v[ini]);

    cout << resp << "\n";
}
