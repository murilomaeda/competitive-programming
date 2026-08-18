#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e6 + 10;
const int LOG = 20;
vector<int> grafo[MAXN];
int dp[MAXN][LOG + 1], marc[MAXN];
int cnt = 1;

void dfs(int v, int p)
{
    dp[v][0] = p;
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz,v);
    }
}

void coloca(int x)
{
    if(marc[x]) return;
    marc[x] = 1;
    cnt++;
    coloca(dp[x][0]);
}

int calc(int x, int resp)
{
    if(!marc[x] && marc[dp[x][0]]) return resp + 1;

    int ini = 0, fim = LOG;

    while(ini < fim)
    {
        int m = (ini + fim + 1)/2;

        if(marc[dp[x][m]]) fim = m - 1;
        else ini = m;
    }

    return calc(dp[x][ini],resp + (1 << ini));
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,K; cin >> N >> K;

    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs(N,N);

    for(int i = 1; i <= LOG; i++)
    {
        for(int j = 1; j <= N; j++)
        {
            dp[j][i] = dp[dp[j][i-1]][i-1];
        }
    }

    marc[N] = 1;

    for(int i = N - 1; i >= 1 && cnt < (N - K); i--)
    {
        if(marc[i]) continue;
        int aux = calc(i,0);


        if(aux > (N - K - cnt)) continue;

        // cerr << aux << " " << cnt << "||\n";
        coloca(i);
    }

    for(int i = 1; i <= N; i++)
    {
        if(!marc[i]) cout << i << " ";
    }

    cout << "\n";
}
