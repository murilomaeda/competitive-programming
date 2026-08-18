#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> N >> M;

	vector<int> v(N + 1);
	vector<pair<int,int>> ord;
	vector<int> cnt(M + 10);
	vector<int> cnt2(N + 10);
	for(int i= 1; i <= N; i++)
	{
		 cin >> v[i];
		 cnt[v[i]]++;
	}
	
	for(int i = 1; i <= M; i++)
		cnt2[cnt[i]]++;
	for(int i = 1; i <= N; i++)
		cnt2[i] += cnt2[i - 1];

	vector<int> dp(M + 10);
	for(int i = 1; i <= M; i++)
	{
		dp[i] = dp[i - 1] + cnt2[i - 1];
		ord.push_back({cnt[i],i});
	}

	int Q; cin >> Q;
	vector<pair<int,int>> queries(Q + 1);
	for(int i = 1; i <= Q; i++)
	{
		cin >> queries[i].first;
		queries[i].second = i;	
	}

	sort(queries.begin() + 1, queries.end());

	vector<int> proc
	for(int i = 1; i <= Q; i++)
	{
		int q = queries[i];

		if(q <= N)
		{
			cout << v[q] << "\n"; 
			continue;
		}

		q -= N;

		if(q > dp[M])
		{
			q -= dp[M];
			int resp = (q%M == 0) ? M : q%M;
			cout << resp << "\n";
			continue;
		}

		int l = 0, r = M;
		while(l < r)
		{
			int m = (l + r)/2;

			if(dp[m] >= q) r = m;
			else l = m + 1;
		}

		q -= dp[r - 1];
		cout << v2[q] << "\n";
	}
}