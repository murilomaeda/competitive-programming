#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e5 + 10;
int marc[MAXN];

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> N >> M;

	vector<int> divisores; divisores.push_back(1);
	map<int,vector<int>> segmentos;
	for(int x = 1; x < N; x++) if(N%x == 0) divisores.push_back(x);

	for(int i = 1; i <= M; i++)
	{
		int a,b; cin >> a >> b;
		int dif = min(abs(a - b), N - abs(a - b));
		int nxtA = (a + dif)%N; if(nxtA == 0) nxtA = N;
		int nxtB= (b + dif)%N; if(nxtB == 0) nxtB = N;

		if(nxtA == b && nxtB == a) continue;
		else if(nxtA == b) segmentos[dif].push_back(a);
		else segmentos[dif].push_back(b);
	}

	bool acabou = false;

	for(int x : divisores)
	{
		bool certo = true;
		for(auto [u,v] : segmentos)
		{
			for(int y : v)
			{
				int nxt = (y + x)%N;
				if(nxt == 0) nxt = N;
				marc[nxt] = 1;
				// cerr << y << " " << nxt << " " << x << "||\n";
			}

			for(int y : v) {if(!marc[y]){certo = false;} marc[y] = 0;}
		}

		if(certo) {acabou = true; break;}
	}

	if(acabou) cout << "Yes\n";
	else cout << "No\n";
}