#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int t; cin >> t;

	if(t <= 360)
	{
		cout << 0 << "\n";
	}
	else if(t <= 390)
	{
		cout << t - 360 << "\n";
	}
	else if(t <= 570)
	{
		cout << 30 << "\n";
	}
	else if(t <= 585)
	{
		cout << t - 540 << "\n";
	}
	else if(t <= 645)
		cout << 45 << "\n";
	else 
		cout << t - 600 << "\n";
}