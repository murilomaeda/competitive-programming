#include<bits/stdc++.h>
#define int long long
using namespace std;

const double eps = 1e-9;

bool eq(double a , double b)
{
	return (abs(a - b) <= eps);
}

bool check(double m, vector<pair<int,int>>& mill, double W)
{
	double sum = 0;

	for(int i = 1; i < mill.size(); i++)
	{
		if(m < 2*mill[i].second) continue;
		sum += (m - 2*mill[i].second)*((double)mill[i].first);
	}

	// cerr << m << " " << sum << "||\n";

	if(sum > W or eq(sum,W)) return true;
	return false;
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);


	int N,W; cin >> N >> W;

	vector<pair<int,int>> mill(N + 1);
	for(int i = 1; i <= N; i++)
	{
		cin >> mill[i].first >> mill[i].second;
	}

	double l = 0, r = 3*(1e9) + 10;

	for(int i = 0; i <= 60; i++)
	{
		double m = (l + r)/2;

		if(check(m,mill,(double) W)) r = m;
		else l = m;
	}

	cout << fixed << setprecision(10) << r << "\n";
}