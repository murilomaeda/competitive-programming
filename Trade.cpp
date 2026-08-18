#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e5 + 10;

int dp[2][MAXN];
vector<pair<int,int>> me;

bool cmp(pair<int,int> a, pair<int,int> b)
{
	if(a.second == b.second) return a.first < b.first;
	return a.second > b.second;
}


int32_t main(){
	ios_base::sync_with_stdio(false); cin.tie(NULL);

	int N,S; cin >> N >> S;
	me = vector<pair<int,int>>(N + 1);
	for(int i = 1; i <= N; i++)
	{
		cin >> me[i].first >> me[i].second;
	}

	sort(me.begin() + 1, me.end(),cmp);

	int resp = 0;
	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= N; j++)
		{
			dp[i%2][j] = min(dp[(i%2)^1][j], dp[(i%2)^1][j - 1] + me[j].first + i*me[j].second);

			if(dp[i%2][j] <= S) resp = max(resp,i);
		}

		for(int j = 1; j <= N; j++)
		{
			dp[(i%2)^1][j] = dp[i%2][j]; 
		}
	}

	cout << resp << "\n";
}