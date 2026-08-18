#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

int dp[MAXN];
int A[MAXN];

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,K; cin >> N >> K;

	for(int i = 1; i <= N; i++)
		cin >> A[i];

	//DP[i] = 1 if who receives the pile with i stones on their turn wins (winning state)
	//DP[i] = 0 if who receives the pile with i stones on their turn loses (losing state)

	dp[0] = 0;

	for(int i = 0; i <= K; i++)
	{
		for(int j = 1; j <= N; j++)
		{
			if(i + A[j] > K) break;
 
			if(dp[i] == 0) 
			{
				dp[i + A[j]] = 1;
			}
		}
	}

	if(dp[K] == 0) cout << "Second\n";
	else cout << "First\n";
}