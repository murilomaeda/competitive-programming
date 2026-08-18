#include<bits/stdc++.h>
#define int long long
using namespace std;

const int INF = 1e18 + 10;
 
void solve()
{
    int N,x; cin >> N >> x;

   	vector<vector<int>> a(N + 1), b(N + 1),;
   	vector<vector<array<int,4>>> prox(N + 2);
    for(int i = 1; i <= N; i++)
    {
    	int m; cin >> m;
    	a[i] = vector<int>(m + 1);
    	b[i] = vector<int>(m + 1);

    	prox[i] = vector<array<int,4>>(m + 1);

    	for(int j = 1; j <= m; j++)
    		cin >> a[i][j];

    	for(int j = 1; j <= m; j++)
    		cin >> b[i][j];

    	int nec = 0;
    	int saldo = 0;
    	int ini = 1;
    	for(int j = 1; j <= m; j++)
    	{
    		nec = max(nec,a[i][j] - saldo);
    		saldo += a[i][j] - b[i][j]
			if(saldo >= 0) 
    		{
    			prox[i][ini] = {nec,saldo,ini,j};
    			nec = 0;
    			saldo = 0;
    			ini = j + 1;
    		}
    	}

        prox[i][ini] = {INF,0,ini,INF};
    }
    set<array<int,4>> s;

    for(int i = 1; i <= N; i++)
    	s.insert(prox[i][1]);

    while(!s.empty())
    {
        auto [nec, saldo, ini, ]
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
