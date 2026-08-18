#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N,M; cin >> N >> M;
	vector<int> v(M + 1);
	for(int i = 1; i <= M; i++)
		cin >> v[i];
	sort(v.begin() + 1, v.end());
	vector<int> psum(M + 1);

	for(int i = 1; i <= M; i++)
	{
		psum[i] = psum[i - 1] + v[i];
	}


	int resp = 0;
	for(int i = 1; i <= M; i++)	
	{	
		psum[i] = psum[i - 1] + v[i];


		int left = lower_bound(v.begin() + 1,v.end(),N - v[i]) - (v.begin());
		if(left >= i)
		{
			v[i] = min(N - 1,v[i]);
			psum[i] = psum[i - 1] + v[i];
			continue;
		}


		resp += ((psum[i - 1] - psum[left - 1]) - (i - left)*max(N-v[i],1LL) + (i - left))*2;

		v[i] = min(N - 1,v[i]);
		psum[i] = psum[i - 1] + v[i];
	}

	cout << resp << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}