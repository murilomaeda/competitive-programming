#include<bits/stdc++.h>
#define INF 0x3f3f3f3f3f3f3f3f
#define int long long
using namespace std;
const int MAXN = 2e5 + 10;
 
void solve()
{
    int N,K; cin >> N >> K;

    vector<int> v(N + 1), cost(N + 1), inGrau(N + 1), temp(N + 1);
    vector<vector<int>> grafo(N + 1);

    for(int i = 1; i <= N; i++)
    {
    	temp[i] = INF;
    	cin >> cost[i];
    }

    for(int i = 1; i <= K; i++)
    {
    	int x; cin >> x;
    	cost[x] = 0;
    }

    for(int i = 1; i <= N; i++)
    {
    	int m; cin >> m;
    	for(int j = 1; j <= m; j++)
    	{
    		int pai; cin >> pai;
    		inGrau[i]++;
    		grafo[pai].push_back(i);
    	}
    }
    queue<int> q;
    for(int i = 1; i <= N; i++) if(inGrau[i] == 0)
    {
    	q.push(i);
    }

    while(!q.empty())
    {
    	int cur = q.front(); q.pop();
    	cost[cur] = min(cost[cur],temp[cur]);

    	for(int viz : grafo[cur])
    	{
    		if(temp[viz] == INF) temp[viz] = 0;
    		inGrau[viz]--;
    		temp[viz] += cost[cur];
    		if(inGrau[viz] == 0) q.push(viz);
    	}

    }

    for(int i = 1; i <= N; i++) cout << cost[i] << " ";
    cout << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
