#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e4 + 10;

int divi[MAXN];
vector<int> primes;

void crivo(int lim)
{
	divi[1] = 1;

	for(int i = 2; i <= lim; i++)
	{
		if(divi[i] == 0) divi[i] = i, primes.push_back(i);

		for(int j : primes)
		{
			if(j > divi[i] or i*j > lim) break;
			divi[i*j] = j;
		}
	}
}

void fact(vector<int>& v, int n)
{
	if(n != divi[n]) fact(v,n/divi[n]);
	v.push_back(divi[n]);
}


int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	crivo(10000);

	int N; cin >> N;

	if(N == 1)
	{
		cout << "1\n";
		return 0;
	}

	vector<int> f;
	fact(f,N);

	int resp = 1;

	int id = 0;
	for(int x : primes)
	{
		if(id == f.size()) break;
		// cerr << f[id] << "||\n";
		for(int i = 1; i < f[id]; i++)
		{
			resp *= x;
		}
		id++;
	}

	cout << resp << "\n";
}