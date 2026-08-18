#include<bits/stdc++.h>
#define int long long
#define INF (int) (1e18)
using namespace std;

void solve()
{
	int N,K; cin >> N >> K;

	string s; cin >> s;
	vector<int> v(N);
	vector<int> dp(N);
	vector<int> dp2(N);
	int first = N + 1;


	for(int &x : v) cin >> x;

	dp[0] = (s[0] == '0' ? 0 : max(0LL,v[0]));
	for(int i = 0; i < N; i++) {if(i >= 1 && s[i] != '0') {dp[i] = max(dp[i - 1] + v[i], max(v[i], 0LL));}}

	dp2[N - 1] = (s[N - 1] == '0' ? 0 : max(0LL,v[N - 1]));
	for(int i = N - 1; i >= 0; i --) if(i < N - 1 && s[i] != '0') dp2[i] = max(dp2[i + 1] + v[i], max(v[i], 0LL));

	for(int i = 0; i < s.size(); i++) if(s[i] == '0') first = min(first,i);

	bool ganhamofml = true;
	bool achamo = false;
	for(int i = 0; i < N; i++)
	{
		if(dp[i] > K)
			ganhamofml = false;
		if(dp[i] == K)
			achamo = true;
	}

	if(!achamo && first == N + 1) ganhamofml = false;

	// for(int i = 0; i < N; i++)	
	// 	cerr << dp[i] << " " << dp2[i] << "||\n";

	if(ganhamofml)
	{
		cout << "Yes\n";
		for(int i = 0; i < N; i++)
		{
			// cerr << dp2[i] << "||\n";
			if(i == first)
			{
				if(i == 0 && i == N - 1)
					cout << K << " ";
				else if(i == N - 1)
					cout << K - dp[i - 1] << " ";
				else if(i == 0)
					cout << K - dp2[i + 1] << " ";
				else
					cout << K - dp[i - 1] - dp2[i + 1] << " ";
			}
			else if(s[i] == '0')
				cout << -INF + 1 << " ";
			else
				cout << v[i] << " ";
		}
		cout << "\n";
	}
	else
		cout << "No\n";
	
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}