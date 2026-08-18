#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 5e4 + 10;
const int MAXK = 5e2 + 10;

int dp[MAXN][MAXK], marc[MAXN], dp2[MAXN][MAXK], resp[MAXN], prof[MAXN];
vector<int> grafo[MAXN];
int n,k;

void reroot(int f, int p)
{
    for(int i = 2; i < MAXK - 1; i++)
    {
        // if(f == 2) cerr << dp[p][i-1] << " " << dp2[f][i-1] << " " << dp2[f][i] << "||\n";
        dp[f][i] = dp[p][i-1] - dp2[f][i - 2] + dp2[f][i];
    }
    dp[f][1] = grafo[f].size();
}

int calc(int v)
{
    int resp = dp[v][k];
    for(int i = (k + 1)/2; i < k; i++)
    {
        if(i != k-i && dp[v][i] != 0) resp += (dp[v][i])*(dp[v][k-i] - 1);

        if(i == k-i && dp[v][i] != 0) resp += (dp[v][i])*(dp[v][i] - 1)/2;
    }

    return resp;
}

void dfs0(int v, int p)
{
    marc[v] = 1;

    dp[v][0] = 1;
    dp2[v][0] = 1;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs0(viz, v);

        for(int i = 1; i < MAXK - 1; i++)
        {
            dp[v][i] += dp[viz][i-1];
            dp2[v][i] += dp2[viz][i-1];
        }
    }
}

int bonga = 0;
void dfs1(int v, int p)
{
    marc[v] = 2;

    cerr << v << " " << calc(v) << "||\n";
    for(int i = 1; i <= n; i++)
    {
        for(int j = 0; j <= k; j++)
            cerr << dp[i][j] << " ";
        cerr << "\n";
    }

    bonga += calc(v);

    for(int viz : grafo[v])
    {
        if(viz == p || marc[viz] == 2) continue;

        reroot(viz, v);

        dfs1(viz,v);


    }
    for(int i = 0 ; i <= k; i++)
    dp[v][i] = dp2[v][i];
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n >> k;

    for(int i = 0; i < n - 1; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs0(1,1);
    dfs1(1,1);

    cout << bonga/(k + 1);
}
