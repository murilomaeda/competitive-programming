#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e3 + 10;

char grid[MAXN][MAXN];
vector<pair<pair<int,int>,char>> resp;
int cnt[MAXN][2][50];
int N,M;

void process(int id, int type, char color)
{
	cnt[id][type][color - 'A'] = 0;
	int lim = (type == 0) ? M : N;

	for(int i = 1; i <= lim; i++)
	{
		char cur = (type == 0) ? grid[id][i] : grid[i][id];
		if(cur == color)
			cnt[i][type^1][color - 'A']--;
	}
	resp.push_back({{id,type},color});
}

void solve(int a, int b)
{
	if(a == 0 || b == 0) return;
	for(int i = 1; i <= N; i++)
	{
		for(int j = 0; ((int)'A' + j) <= (int) 'Z'; j++) if(b == cnt[i][0][j])
		{
			process(i,0,((char) ('A' + j)));
			return solve(a - 1,b);
		}
	}

	for(int i = 1; i <= M; i++)
	{
		for(int j = 0; ((int)'A' + j) <= (int) 'Z'; j++) if(a == cnt[i][1][j])
		{
			process(i,1,((char) ('A' + j)));
			return solve(a,b-1);
		}
	}

}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> N >> M;

	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= M; j++)
		{
			cin >> grid[i][j];
			cnt[i][0][grid[i][j] - 'A']++;
		}
	}

	for(int i = 1; i <= M; i++)
	{
		for(int j = 1; j <= N; j++)
		{
			cnt[i][1][grid[j][i] - 'A']++;
		}
	}

	solve(N,M);

	reverse(resp.begin(),resp.end());
	cout << resp.size() << "\n";

	for(pair<pair<int,int>,char> cur : resp)
	{
		if(cur.first.second == 0)
			cout << "R ";
		else
			cout << "K ";

		cout << cur.first.first << " " << cur.second << "\n";
	}
}