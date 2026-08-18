#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N; cin >> N;
	map<int,int> coluna,linha,NE,NW;

	bool deu = false;
	for(int i = 0; i < N; i++)
	{
		int x,y; cin >> x >> y;
		coluna[x]++; 
		linha[y]++;
		NE[x - y]++;
		NW[x + y]++;
	}

	int resp = 0;
	for(auto [u,v] : coluna) {resp += v*(v - 1); }
	for(auto [u,v] : linha) {resp += v*(v - 1);}
	for(auto [u,v] : NE) {resp += v*(v - 1);}
	for(auto [u,v] : NW) {resp += v*(v - 1);}
	cout << resp << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;
	while(T--)
		solve();
}