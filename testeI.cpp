#include<bits/stdc++.h>
using namespace std;

#define int long long

int32_t main(){
	ios_base::sync_with_stdio(false); cin.tie(NULL);

	//int n; cin >> n;
	int n = 20;
	vector<vector<int>> dp(n+10, vector<int>(n+10, 0));
	dp[1][1] = 1;
	for(int i=1; i<=n; ++i){
		for(int j=1; j<=n; ++j){
			if(i==1 && j==1) continue;
			dp[i][j] = dp[i-1][j] + dp[i][j-1];
		}
	}

	cout << dp[n][n] << "\n";
}