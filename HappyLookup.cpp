#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

vector<int> grafo[MAXN];
int marc[MAXN][2];


void dfs(int v, int type)
{
	marc[v][type] = 1;

	for(int viz : grafo[v])
	{
		if(marc[viz][type]) continue;
		dfs(viz,type);
	}

}


int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> N >> M;

	for(int i = 1; i <= M; i++)
	{
		int a,b; cin >> a >> b;

		grafo[a].push_back(b);
	}

	int a,b; cin >> a >> b;

	dfs(a,0);
	dfs(b,1);

	for(int i = 1; i <= N; i++)
	{
		if(marc[i][0] && marc[i][1])
		{
			cout << "yes\n" << i << "\n";
			return 0;
		}
	}
	cout << "no";
}