#include<bits/stdc++.h>
using  namespace std;

void solve()
{
	int N,K; cin >> N >> K;

	vector<int> v(N);

	vector<int> cnt(4*N);
	for(int i = 0; i < N; i++) {cin >> v[i]; cnt[v[i]]++;}
	sort(v.begin(),v.end());

	int resp = 1;
	int cur = 0;
	for(int i = 1; i <= N; i++)
	{
		while(cur <= N and v[cur] < i)
			cur++;

		int id = lower_bound(v.begin(),v.end(),4*i) - v.begin();
		int cDel = id - cur + 1 - cnt[i] - cnt[2*i] - cnt[3*i] + cur - 1;
		if(cDel > K) continue;
		resp = i; 
	}	

	cout << resp << "\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}