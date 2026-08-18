#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e7 + 10;
const int MAXM = 4e5 + 10;
int marc[MAXN], sum[MAXM];
int cnt = 0;
void sieve()
{
	for(int i = 2; cnt < MAXM; i++)
	{
		if(!marc[i])
		{
			cnt++;
			sum[cnt] = sum[cnt - 1] + i;
			for(int j = i*i; j <= MAXN; j += i)
				marc[j] = 1;
		}
	}
}


void solve()
{
	int N; cin >> N;

	multiset<int> v;
	int soma = 0;
	for(int i = 1; i <= N; i++)
	{
		int x; cin >> x;
		soma += x;
		v.insert(x);
	}
	while(v.size() > 1 && soma <  sum[v.size()])
	{
		soma -= *(v.begin());
		v.erase(v.begin());
	}

	cout << N - v.size() << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;
	sieve();
	while(T--)
		solve();
}