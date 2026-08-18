#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int MAXN = 2e5 + 10;
const int MAXK = 2e2 + 10;
int N,K;

vector<int> grafo[MAXN];
int tin[MAXN], tout[MAXN],rev[MAXN];
int b[MAXN];
int dp[MAXN][MAXK];
int psum[MAXN];

int timer = 0;

void dfs(int v, int p)
{
    tin[v] = ++timer;
    rev[timer] = v;
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz,v);
    }

    tout[v] = timer;
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> N >> K;

    for(int i = 1; i <= N; i++)
    {
        cin >> b[i];
    }

    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs(1,1);

    for(int i = N; i >= 1; i--)
    {
        psum[i] = psum[i + 1] + b[rev[i]];

        dp[i][0] = psum[i];
        for(int j = 1; j <= K; j++)
        {
            dp[i][j] = -INF;
        }
    }
    for(int i = N; i >= 1; i--)
    {
        for(int j = 1; j <= K; j++)
        {
            dp[i][j] = max(dp[i + 1][j] + b[rev[i]],dp[tout[rev[i]] + 1][j-1]);
            // cerr << i << " " << j << " " << rev[i] << " " << psum[i] - psum[tout[rev[i]] + 1] << "||\n";;
        }
    }

    cout << dp[1][K] << "\n";
}
