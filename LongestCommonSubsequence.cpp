#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e3 + 10;

int dp[MAXN][2];

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> N >> M;

	vector<int> a(N + 1), b(M + 1);
	for(int i = 1; i <= N; i++) cin >> a[i];
	for(int i = 1; i <= M; i++) cin >> b[i];

	if(a.size() < b.size()) {swap(a,b); swap(N,M);}
	

	int aux = 0;
	vector<int> rec(M + 1);
	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= M; j++)
		{
			if(a[i] == b[j])
			{
				if(dp[j][aux^1] < dp[j - 1][aux^1] + 1) rec[j] = b[j];
				dp[j][aux] = max(dp[j][aux^1], dp[j - 1][aux^1] + 1);
			}
			else
				dp[j][aux] = max(dp[j][aux],dp[j - 1][aux]);
		}
		for(int j = 1; j <= M; j++)
		{
			dp[j][aux^1] = dp[j][aux];
		}

		aux ^= 1;
	}

	vector<int> resp;

	for(int j = 1; j <= M; j++)
	{
		if(dp[j][aux^1] > dp[j - 1][aux^1]) resp.push_back(rec[j]);
	}

	cout << resp.size() << "\n";
	for(int x : resp) cout << x << " ";
}