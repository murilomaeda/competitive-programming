#include<bits/stdc++.h>
using namespace std;
const int MAXN = 160;

int marc[MAXN], col[MAXN];
int dfs(int v, int c, vector<vector<int>>& grafo)
{
	int cnt = 1;
	marc[v] = 1;

	for(int viz : grafo[v])
	{
		if(marc[viz] or col[viz] != c) continue;

		cnt += dfs(viz,c,grafo);
	}
	return cnt;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	for(int i = 1; i <= N; i++) cin >> col[i];

	int resp = 0;
	vector<vector<int>> grafo(MAXN);
	for(int i = 0; i < (1 << 16); i++)
	{
		int cnt = 1;
		vector<deque<int>> pile(20);
		pile[0].push_back(1);
		for(int j = 2; j <= 17; j++)
		{
			if(cnt >= N) break;
			if((1 << (j - 2))&i)
			{
				int lim = min(N,cnt + j);
				for(int k = cnt + 1; k <= lim; k++)
				{
					int line = k - (cnt + 1);
					if(k != lim) 
					{
						grafo[k].push_back(k + 1);
						grafo[k + 1].push_back(k);
					}

					if(!pile[line].empty())
					{
						grafo[k].push_back(pile[line].back());
						grafo[pile[line].back()].push_back(k);
					}

					if(line - 1 >= 0 and !pile[line - 1].empty())
					{
						grafo[k].push_back(pile[line - 1].back());
						grafo[pile[line - 1].back()].push_back(k);
					}
				}
				for(int k = cnt + 1; k <= lim; k++)
				{
					int line = k - (cnt + 1);
					pile[line].push_back(k);
				}
				cnt = lim;
			}
			else
			{
				int lim = min(N,cnt + j);
				for(int k = cnt + 1; k <= lim; k++)
				{
					int line = k - (cnt + 1);
					if(k != lim) 
					{
						// cerr << k << " " << 1 << "here||\n";

						grafo[k].push_back(k + 1);
						grafo[k + 1].push_back(k);
					}

					if(!pile[line].empty())
					{
						// cerr << k << " " << 2 << "here||\n";

						grafo[k].push_back(pile[line].front());
						grafo[pile[line].front()].push_back(k);
					}

					if(line - 1 >= 0 and !pile[line - 1].empty())
					{
						grafo[k].push_back(pile[line - 1].front());
						grafo[pile[line - 1].front()].push_back(k);
					}
				}
				for(int k = cnt + 1; k <= lim; k++)
				{
					int line = k - (cnt + 1);
					pile[line].push_front(k);
				}
				cnt = lim;
			}
		}

		for(int j = 1; j <= N; j++)
		{
			// cerr << j << ": ";
			// for(int viz : grafo[j]) cerr << viz << " ";
			// cerr << "||\n"; 
			if(marc[j]) continue;

			resp = max(resp,dfs(j,col[j],grafo));
		}
		// cerr << "\n";

		for(int j = 1; j <= N; j++) {marc[j] = 0; grafo[j].clear();}

	}
	cout << resp << "\n";
}