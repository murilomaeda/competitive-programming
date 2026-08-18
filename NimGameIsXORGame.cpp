#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;
	vector<int> v(N + 1);
	vector<int> bits(32);
	int tot = 0;
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		for(int j = 0; j <= 30; j++)
		{
			if(v[i]&(1<<j)) bits[j] ^= 1;
		}

		tot ^= v[i];
	}

	int resp = 0;
	for(int i = 1; i <= N; i++)
	{
		int sub = 0;

		for(int j = 0; j <= 30; j++)
		{
			int sem = bits[j];
			if(v[i]&(1<<j)) sem ^= 1;
			if(sem == 1) sub += (1 << j);
		}
		if(sub < v[i]) resp++;
	}
	if(tot == 0) resp++;
	if(N == 1) resp = 0;
	cout << resp << "\n";

}

int main()
{
	cin.tie(0)->sync_with_stdio(0);
	int T; cin >> T;

	while(T--)
		solve();
}