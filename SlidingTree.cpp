#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 2e5 + 10;
int pr[MAXN],marc[MAXN];
vector<int> grafo[MAXN];

void getPath(int cur)
{
	marc[cur] = 1;
	for(int viz : grafo[cur])
	{
		if(pr[viz] == pr[cur] - 1)
			getPath(viz);

	}
}

pair<int,int> dfs(int v, int p, int prof)
{
	pair<int,int> resp = {prof,v};	
	pr[v] = prof;
	for(int viz : grafo[v])
	{
		if(viz == p) continue;

		pair<int,int> cur = dfs(viz,v,prof + 1);
		resp = max(resp,cur);
	}

	return resp;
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

	pair<int,int> B = dfs(1,1,0);
	pair<int,int> A = dfs(B.second,B.second,0);

	getPath(A.second);
	if(A.first == N - 1)
	{
		cout << "-1\n";
	}
	else
	{
		int r1 = -1,r2 = -1,r3 = -1;
		for(int i = 1; i <= N; i++)
		{
			int cnt1 = 0, cnt0 = 0;
			if(marc[i] == 1)
			{
				// cerr << i << "||\n";
				r1 = i;
				for(int viz : grafo[i])
				{
					if(marc[viz] == 1)
					{
						if(cnt1 == 0) r2 = viz;
						cnt1++;
					}
					else
					{
						if(cnt0 == 0) r3 = viz;
						cnt0++;
					}
				}
			}
			// cerr << r1 << " " << r2 << r3 << "||\n";
			if(r1 != -1 && r2 != -1 && r3 != -1)
				break;
			else
			{
				r1 = -1;
				r2 = -1;
				r3 = -1;
			}
		}
		cout << r2 << " " << r1 << " " << r3 << "\n";
	}

	for(int i = 1; i <= N; i++)
	{
		grafo[i].clear();
		pr[i] = 0;
		marc[i] = 0;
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
