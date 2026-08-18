#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;
	string s; cin >> s;

	//RD comeca com N soh pq eu to com preguiça de fazer outro for :/
	int WE = 0,RD = N;
	int WComeco = 0, RFinal = 0;

	bool achouR = false, achouW = false;
	for(int i = 0; i < N; i++)
	{
		if(s[i] == 'W') WE++;
		else 
		{
			achouR = true;
			RD--;
		}

		if(!achouR && s[i] == 'W')
			WComeco++;
	}

	for(int i = 2*N - 1; i >= N; i--)
	{
		if(s[i] == 'W') achouW = true;

		if(!achouW)
			RFinal++;
	}

	bool WCerto = (WE%2 == 0) && (WComeco >= WE/2);
	bool RCerto = (RD%2 == 0) && (RFinal >= RD/2);

	if(WCerto && RCerto) cout << "YES\n";
	else cout << "NO\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}