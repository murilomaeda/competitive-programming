#include<bits/stdc++.h>
using namespace std;
const int MAXN = 3e3 + 10;

vector<int> grafo[MAXN];
int marc[MAXN], prof[MAXN];
int dfs(int v, int ini)
{
	marc[v] = ini;
	int mx = prof[v];
	for(int viz : grafo[v])
	{
		if(marc[viz] == ini) continue;

		prof[viz] = prof[v] + 1;
		mx = max(mx,dfs(viz,ini));
	}
	return mx;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);
	srand(time(0));

	int N,M; cin >> N >> M;

	for(int i = 1; i <= M; i++)
	{
		int a,b; cin >> a >> b;

		grafo[a].push_back(b);
		grafo[b].push_back(a);
	}

	int resp = 0;
	int cnt = 25;
	while(cnt--)
	{
		for(int i = 1; i <= N; i++)
		{
			random_shuffle(grafo[i].begin(),grafo[i].end());
		}

		for(int i = 1; i <= N; i++)
		{
			prof[i] = 0;
			resp = max(resp,dfs(i,i));
		}	
	}

	cout << resp << "\n";
}