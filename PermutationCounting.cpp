#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;

void solve()
{
	int N,K; cin >> N >> K;

	vector<int> v(N + 1);
	vector<int> oc;
	map<int,int> cnt;

	int menor = INF;
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		menor = min(menor,v[i]);
		cnt[v[i]]++;
	}

	for(auto [a,b] : cnt)
	{
		// cerr << a << " occ\n";
		if(a != menor  && (a - menor)*(cnt[menor]) <= K)
		{
			// cerr << a << " <---- novo menor\n";
			K -= (a - menor)*(cnt[menor]);
			cnt[a] += cnt[menor];
			menor = a;
		}
		else if(a != menor)
		{
			int aux = menor;
			menor = K/cnt[menor] + menor;
			K -= (menor - aux)*cnt[aux];
			cnt[menor] = cnt[aux];
			break;
		}
	}

	int aux = menor;
	menor = K/cnt[menor] + menor;
	K -= (menor - aux)*cnt[aux];
	cnt[menor] = cnt[aux];

	int resp = N*menor - (N - 1);
	resp += K + (N - cnt[menor]);

	cout << resp << "\n";	
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}