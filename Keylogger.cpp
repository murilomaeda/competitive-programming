#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 800;
const int MOD = 1e9 + 7;

vector<int> T[MAXN];
int dp[MAXN];

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int K,L; cin >> K >> L;


	for(int i = 1; i <= K; i++)
	{
		for(int j = 1; j <= K; j++)
		{
			int cur; cin >> cur;

			T[i].push_back(cur);
		}
	}

	int N; cin >> N;
	vector<int> v(N + 1);

	for(int i = 1; i < N; i++) cin >> v[i];
	for(int i = 1; i <= K; i++) dp[i] = 1;

	for(int i = 2; i <= N; i++)
	{	
		int p = v[i - 1];
		vector<int> psum(K + 1);
		for(int j = 1; j <= K; j++)
		{
			int lower  = lower_bound(T[j].begin(),T[j].end(),p - L) - T[j].begin();
			int upper = upper_bound(T[j].begin(),T[j].end(),p + L) - T[j].begin();
			if(lower + 1 <= K) {psum[lower + 1] += dp[j]; psum[lower + 1] += 3*MOD; psum[lower + 1] %= MOD;}
			if(upper + 1 <= K) {psum[upper + 1] -= dp[j]; psum[upper + 1] += 3*MOD; psum[upper + 1] %= MOD;}
		}

		for(int j = 1; j <= K; j++)
		{
			psum[j] += psum[j - 1]; psum[j] += 3*MOD; psum[j] %= MOD;
			dp[j] = psum[j]; dp[j] %= MOD;
		}
	}

	int resp = 0;
	for(int i = 1; i <= K; i++) {resp += dp[i]; resp %= MOD;}

	cout << resp << "\n";

}