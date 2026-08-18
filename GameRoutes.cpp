#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;
const int MOD = 1e9 + 7;

vector<int> grafo[MAXN];
int dp[MAXN], ingrau[MAXN];

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,m; cin >> n >> m;

    for(int i = 0; i < m; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        ingrau[b]++;
    }


    queue<int> q;
    dp[1] = 1;
    for(int i = 1; i <= n; i++)
    {
        if(ingrau[i] == 0) q.push(i);
    }

    while(!q.empty())
    {
        int cur = q.front();
        q.pop();

        for(int viz : grafo[cur])
        {
            dp[viz] += dp[cur];
            dp[viz] %= MOD;

            ingrau[viz]--;

            if(ingrau[viz] == 0)
                q.push(viz);
        }
    }

    cout << dp[n];
}
