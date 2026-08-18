#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 1e6 + 10;
const int INF = 1e9;

int dist[MAXN],marc[MAXN];
vector<int> grafo[MAXN];
map<pair<int,int>,int> mult;
int dp[MAXN][2];
int N,M,S,T;

void bfs()
{
    for(int i = 1; i <= N; i++) dist[i] = INF;

    dist[S] = 0;
    dp[S][0] = 1;
    queue<int> q; q.push(S);

    while(!q.empty())
    {
        int cur = q.front(); q.pop();

        for(int viz : grafo[cur])
        {

            if(dist[viz] == INF)
            {
                dist[viz] = dist[cur] + 1;
                q.push(viz);
            }

            if(dist[viz] == dist[cur] + 1)
            {
                dp[viz][0] += (dp[cur][0]*mult[{cur,viz}])%MOD;
                dp[viz][0] %= MOD;
            }

            if(dist[viz] == dist[cur])
            {
                dp[viz][1] += (dp[cur][0]*mult[{cur,viz}])%MOD;
                dp[viz][1] %= MOD;
            }

        }
    }
}

void calc()
{
    queue<int> q; q.push(S);
    while(!q.empty())
    {
        int cur = q.front(); q.pop();
        marc[cur] = 1;

        // cerr << cur << "||\n";
        for(int viz : grafo[cur])
        {

            if(dist[viz] == dist[cur] + 1)
            {
                // cerr << cur << " " << viz << " " << dp[cur][1] << "||\n";
                dp[viz][1] += (dp[cur][1]*mult[{cur,viz}])%MOD;
                dp[viz][1] %= MOD;
            }

            if(dist[viz] == dist[cur] + 1 and !marc[viz]) q.push(viz);
        }
    }
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> N >> M >> S >> T;

    for(int i = 1; i <= M; i++)
    {
        int a,b; cin >> a >> b;

        if(mult[{a,b}] == 0) grafo[a].push_back(b); 
        if(mult[{a,b}] == 0) grafo[b].push_back(a);

        mult[{a,b}]++;
        mult[{b,a}]++;
    }
}