#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;
	vector<vector<int>> v(N + 1);
	vector<int> rank(N + 1);

	int mx = 0;
	for(int i = 1; i <= N; i++)
	{
		int K; cin >> K;
		mx = max(mx,K);
		for(int j = 1; j <= K; j++)
		{
			int aux; cin >> aux;
			v[i].push_back(aux);
		}
	}

	vector<vector<int>> len(mx + 1);
	for(int i = 1; i <= N; i++) 
	{
		len[v[i].size()].push_back(i);
	}

	vector<int> active;
	vector<int> rev(N + 1);
	vector<int> resp(mx + 1);
	for(int i = mx; i >= 1; i--)
	{
		vector<array<int,3>> cur; 
		for(int id : len[i])
		{
			active.push_back(id);
			rank[id] = -1;
		}
		for(int id : active)
			cur.push_back({v[id][i - 1],rank[id],id});
		sort(cur.begin(),cur.end());
		resp[i] = cur[0][2];
		for(int i = 0; i < cur.size(); i++)
		{	
			array<int,3> x = cur[i];
			rank[x[2]] = i;
			rev[i] = x[2];
		}
	}
	
	vector<int> ans;

	while(ans.size() < mx)
	{
		int id = resp[ans.size() + 1];

		for(int i = ans.size(); i < v[id].size(); i++) ans.push_back(v[id][i]);
	}

	for(int x : ans) cout << x << " ";
	cout << "\n";


}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}