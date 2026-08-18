#include<bits/stdc++.h>
using namespace std;

double sq(int a)
{
	return (double)a * (double) a;
}

double dist(pair<int,int> a, pair<int,int> b)
{
	return sqrt(sq(a.first - b.first) + sq(a.second - b.second));
}

void solve()
{
	pair<int,int> c1,c2;
	int r1,r2;
	int K;
	int mx = 0;
	cin >> c1.first >> c1.second >> r1;
	cin >> c2.first >> c2.second >> r2;

	cin >> K;

	cerr << dist(c1,c2) << "||\n";
	if(dist(c1,c2) + min(r1,r2) < max(r1,r2))
	{
		mx = 2*(max(r1,r2));
	}
	else if(dist(c1,c2) <= r1 + r2)
	{
		mx = dist(c1,c2) + r1 + r2;
	}
	else
	{
		mx = 2*max(r1,r2);
	}


	if(mx < K) cout << "NO\n";
	else cout << "YES\n";

}

int main()
{
	cin.tie(0)->sync_with_stdio(0);
	int T; cin >> T;

	while(T--) solve();
}