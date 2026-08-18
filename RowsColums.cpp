#include<bits/stdc++.h>
using namespace std;
const int MAXN = 310;
int L[MAXN][MAXN], U[MAXN][MAXN], P1[MAXN][MAXN], P2[MAXN][MAXN];



void solve()
{
	int N,M; cin >> N >> M;

	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= M; j++)
		{
			cin >> L[i][j];
			if(i == 1 || j == 1) P[i][j] = L[i][j];
		}
	}

	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= M; j++)
			cin >> U[i][j];
	}

	for(int i = 2; i <= N; i++)
	{
		int d1 = P[i][1] - P[1][1];
		for(int j = 2; j <= M; j++)
			P[i][j] = P[1][j] + d1;
	}

	bool dah = true;
	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= M; j++)
			if(P[i][j] < L[i][j] || P[i][j] > U[i][j])
				dah = false;
	}	

	if(!dah) {cout << "NO\n"; return;}


	cout << "YES\n";

	for(int i = 1; i <= N; i++)
	{
		for(int j = 1; j <= M; j++)
			cout << P[i][j] << " ";
		cout << "\n";
	}
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}