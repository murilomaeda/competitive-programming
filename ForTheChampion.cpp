#include<bits/stdc++.h>
#define int long long
#define INF 1e9
using namespace std;

int query(char dir, int K)
{
	cout << "? " << dir << " " << K << "\n";
	int dist; cin >> dist;
	return dist;
}

void solve()
{
	int N; cin >> N;
	int m1 = 2*INF, m2 = 2*INF;
	for(int i = 1; i <= N; i++)
	{
		int x,y; cin >> x >> y;

		m1 = min(m1,(-x-y));
		m2 = min(m2,(-x+y));
	}

	query('U',INF);
	query('U',INF);
	query('R',INF);
	int d1 = query('R',INF);

	query('D',INF);
	query('D',INF);
	query('D',INF);
	int d2 = query('D',INF);

	int c1 = d1 - m1 - 4*INF;
	int c2 = d2 - m2 - 4*INF;

	int X = (c1 + c2)/2;
	int Y = (c1 - c2)/2;

	cout << "! " << X << " " << Y<< "\n"; 
}

int32_t main()
{
	int T; cin >> T;

	while(T--)
		solve();
}