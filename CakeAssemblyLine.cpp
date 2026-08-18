#include<bits/stdc++.h>
using namespace std;

const int INF = 1e9;

void solve()
{
	int N,W,H; cin >> N >> W >> H;

	vector<int> a(N + 1);
	vector<int> b(N + 1);

	for(int i = 1; i <= N; i++) cin >> a[i];
	for(int i = 1; i <= N; i++) cin >> b[i];

	int shift = (b[1] + H - (a[1] + W));
	
	bool dah = true; 
	int canR = INF;
	for(int i = 1; i <= N; i++)
	{
		a[i] += shift;

		if(a[i] - W <= b[i] - H && b[i] + H <= a[i] + W) canR = min(canR,(b[i] - H - (a[i] - W)));
		if(a[i] - W > b[i] - H) dah = false;
		if(a[i] + W < b[i] + H) 
		{
			if(canR >= (b[i] + H) - (a[i] + W))
			{
				canR -= (b[i] + H) - (a[i] + W);
				shift += (b[i] + H) - (a[i] + W);
				a[i] += (b[i] + H) - (a[i] + W);
				canR = min(canR,(b[i] - H - (a[i] - W)));
			}
			else dah = false;
		}

		if(!dah) break;
	}

	if(dah) cout << "Yes\n";
	else cout << "No\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--) 
		solve();
}