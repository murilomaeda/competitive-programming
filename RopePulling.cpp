#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 2e5 + 10;
const int MOD = 998244353;

vector<int> grafo[MAXN];
int marc[MAXN];

bool temCiclo(int v, int p)
{
	// cerr << v << " " << p << "||\n";
	marc[v]++;

	bool tem = false;
	for(int viz : grafo[v])
	{
		// cerr << v << " " << viz << " " << marc[viz] << "||\n";
		if(viz == p) continue;

		if(marc[viz] == 1) {tem = true;}
		if(marc[viz] == 2) continue;
		tem = temCiclo(viz,v) || tem;
	}
	return tem;
}

int exp(int a, int b)
{
	if(b == 0) return 1;
	if(b%2 == 0) {int aux = exp(a,b/2); return (aux*aux)%MOD;}
	else return (a*exp(a,b-1))%MOD;
}

void solve()
{
	int N; cin >> N;

	for(int i = 1; i <= N; i++)
	{
		int a,b; cin >> a >> b;

		grafo[a].push_back(b);
		grafo[b].push_back(a);
	}

	int nComp = 0, nCiclo = 0;

	for(int i = 1; i <= N; i++)
	{
		if(!marc[i])
		{
			// cerr << i << "||\n";
			nComp++;
			nCiclo += temCiclo(i,i);
		}
	}

	// cerr << nCiclo << "||\n";
	if(nCiclo == nComp) cout << exp(2,nCiclo) << "\n";
	else cout << "0\n";

	for(int i = 1; i <= N; i++)
	{
		marc[i] = 0;
		grafo[i].clear();
	}
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
	{
		solve();
	}
}