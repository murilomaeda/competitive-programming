#include<bits/stdc++.h>
#pragma GCC optimize("O3")
using namespace std;

void solve()
{
	int N,M; cin >> N >> M;

	vector<int> marc(3*N + 1);
	vector<int> matching; matching.reserve(M);
	int cnt = 0;
	for(int i = 1; i <= M; i++)
	{
		int u,v; cin >> u >> v;

		if(!marc[u] &&  !marc[v])
		{
			cnt += 2;
			marc[u] = 1;
			marc[v] = 1;
			matching.push_back(i);
		}
	}

	if(cnt >= 2*N)
	{
		cout << "Matching\n";
		cnt = 0;
		for(int x : matching) {cout << x << " "; cnt++; if(cnt == N) break;}
		cout << "\n";
	}
	else
	{
		cout << "IndSet\n";
		cnt = 0;
		for(int i = 1; cnt < N && i <= 3*N; i++) if(!marc[i]) {cout << i << " "; cnt++;}
		cout << "\n";
	}

}

int main()
{
	cin.tie(0)->sync_with_stdio(0);
	int T; cin >> T;

	while(T--)
		solve();
}