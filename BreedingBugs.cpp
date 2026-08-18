#include<bits/stdc++.h>
using namespace std;
const int MAXP = 2e7 + 10;
const int MAXN = 800;
int primes[MAXP], marc[MAXN];
vector<int> grafo[MAXN];


void crivo()
{
	for(int i = 2; i < MAXP; i++)
	{
		if(primes[i]) continue;
		for(int j = i; j < MAXP; j += i) primes[j] = i;
	}
}

vector<int> cnt1,cnt2;
int rev[MAXN];
void dfs(int v, int c)
{
	// cerr << v << " " << c << "||\n";
 
	marc[v] = c;
	if(c == -1) {cnt1.push_back(v); rev[v] = cnt1.size() - 1;}
	else {cnt2.push_back(v); rev[v] = cnt2.size() - 1;}
 
	for(int viz : grafo[v])
	{
		if(marc[viz]) continue;
 
		dfs(viz,c*(-1));
	}
}


mt19937 rng((int) chrono::steady_clock::now().time_since_epoch().count());
struct kuhn{
	int n,m;

	vector<vector<int>> g;
	vector<int> vis, ma, mb;

	kuhn(int n_, int m_) : n(n_), m(m_), g(n), vis(n + m), ma(n, -1), mb(m, -1) {}

	void add(int a, int b) {g[a].push_back(b);}

	bool dfs(int i)
	{
		vis[i] = 1;
		for(int j : g[i]) if(!vis[n + j]) {
			vis[n + j] = 1;
			if(mb[j] == -1 or dfs(mb[j])) {
				ma[i] = j, mb[j] =i;
				return true;
			}
		}
		return false;
	}

	int matching()
	{
		int ret = 0, aum = 1;
		for(auto& i : g) shuffle(i.begin(),i.end(),rng);
		while(aum) {
			for(int j = 0; j < m; j++) vis[n + j] = 0;
			aum = 0;
			for(int i = 0; i < n; i++)
				if(ma[i] == -1 and dfs(i)) ret++, aum = 1;
		}
		return ret;
	}
};



int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	vector<int> v(N + 1);
	bool tem1 = false;
	int extra = 0;
	for(int i = 1; i <= N; i++) 
	{
		cin >> v[i];
		if(v[i] == 1 and !tem1) tem1 = true;
		else if(v[i] == 1 and tem1)
		{
			v[i] = -1;
			extra++;
		}
	}
	crivo();
	int M = 0;
	
	for(int i = 1; i <= N; i++)
	{
		if(v[i] == -1) continue;
		for(int j = i + 1; j <= N; j++)
		{	
			if(v[j] == -1) continue;
			if(primes[v[i] + v[j]] == v[i] + v[j])
			{
				grafo[i].push_back(j);
				grafo[j].push_back(i);
			}
		}
	}
	int resp = 0;
	for(int i = 1; i <= N; i++)
	{
		if(v[i] == -1) continue;
		if(!marc[i])
		{
			dfs(i,1);
		}
	}
	// cerr << cnt1 << " " << cnt2 << "||\n";
	kuhn k = kuhn(cnt1.size(),cnt2.size());
	for(int i = 0 ; i < cnt1.size(); i++)
	{
		for(int viz : grafo[cnt1[i]])
		{
			k.add(i,rev[viz]);
			// k.add(rev[viz],i);
		}
	}
	// cerr << ";alksdjf;laf";
	cout << N - extra - k.matching() << "\n";
}