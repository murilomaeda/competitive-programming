#include<bits/stdc++.h>
#pragma GCC optimize("Ofast")
// #pragma GCC optimize("unroll-loops")
using namespace std;
typedef long long ll;

const int MAX = 4e7 + 10;
const int MAXN = 1e3 + 10;

int divi[MAX];
vector<int> primes;
ll v[MAXN];
vector<pair<ll,int>> grafo[MAXN];
void crivo()
{
	ll lim = MAX;
	for(int i = 1; i < lim; i++) divi[i] = 1;

	for(int i = 2; i < lim; i++) if(divi[i] == 1)
	{
		primes.push_back(i);
		for(int j = i; j < lim; j += i) divi[j] = i;
	}
}

ll exp(ll a, int b)
{
	if(b == 0) return 1;
	ll aux = exp(a,b/2);
	aux *= aux;
	if(b%2 == 1) aux *= a;
	return aux;
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);
	primes.reserve(3000000);
	crivo();

	int M,N,K; cin >> M >> N >> K;

	for(int i = 1; i <= N; i++) cin >> v[i];

	for(int i = 1; i <= K; i++)
	{
		int a,b,c; cin >> a >> b >> c;
		grafo[a].push_back({b,c});
	}

	int cur = 1;
	// cerr << primes[0] << "||\n";
	// cerr << primes[0] << " " << v[grafo[cur][0].first] << "\n";
	for(ll x : primes)
	{
		if(cur > M) break;
		if(v[grafo[cur][0].first]%x != 0) continue;

		for(pair<int,int> viz : grafo[cur])
		{
			v[viz.first] /= exp(x,viz.second);
		}
		cur++;
		cout << x << " ";
	}

	ll last = MAX - 1;
	while(cur <= M)
	{
		ll l = last, r = 1e15;

		while(l < r)
		{
			ll m = (l + r)/2LL;

			if(exp(m,grafo[cur][0].second) >= v[grafo[cur][0].first]) r = m;
			else l = m + 1;
		}
		cur++;
		last = r;
		cout << r << " ";
	}
}