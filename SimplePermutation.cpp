#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5 + 10;

int divi[MAX];
vector<int> primes;

void crivo(int lim) {
	divi[1] = 1;
	for(int i = 2; i <= lim; i++) {
		if(divi[i] == 0) divi[i] = i, primes.push_back(i);
		for(int j : primes) {
			if(j > divi[i] or i*j > lim) break;
			divi[i*j] = j;
		}
	} 
}

void solve()
{
	int N; cin >> N;

	int x = primes[lower_bound(primes.begin(),primes.end(),N/2) - primes.begin()];
		// if(x > N) break;
		int cur = x;
		bool deu = true;
		int dif = 1;
		int sig = -1;
		// // cerr << x << " ";
		// for(int i = 2; i <= N; i++)
		// {
		// 	int add = x + dif*sig;
		// 	if(add > N or add < 1) continue;
		// 	cur += add;
		// 	sig *= -1;

		// 	if(i%2 == 1) dif++;
		// 	// cerr << cur << " ";
		// 	if(ceil(((double) cur)/i) != x) break;
		// 	// cerr << "here\n";
		// 	if(i >= N/3 - 1) deu = true;
		// }
		// cerr << "||\n";
		if(deu)
		{
			dif = 1;
			sig = -1;
			cout << x << " ";
			for(int i = 2; i <= 2*N; i++)
			{
				int add = x + dif*sig;
				sig *= -1;
				if(i%2 == 1) dif++;
				if(add > N or add < 1) continue;
				cout << add << " ";

			}
			cout << "\n";
			// break;
		}
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;
	crivo(100001);
	while(T--) 
		solve();
}