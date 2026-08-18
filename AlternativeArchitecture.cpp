#include<bits/stdc++.h>
#define int long long
using namespace std;

map<int,int> isPerfect;
void precalc()
{
	for(int i = 1; i <= 1000000; i++) isPerfect[i*i] = i;
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);
	precalc();
	int a,b; cin >> a >> b;
	a--; b--;
	if(a > b) swap(a,b);
	int resp = 0;

	if(a != b) resp += 2;
	else resp++;

	vector<pair<int,int>> sides;

	for(int i = 1; i*i <= a*a and a*a - i*i >= i*i; i++)
	{
		// cerr << i << " " << a*a - i*i << "||\n";
		if(isPerfect[a*a - i*i] != 0) sides.push_back({isPerfect[a*a - i*i],i});
	}

	for(auto [u,v] : sides)
	{
		if((b*u)%a != 0LL or (b*v)%a != 0LL) continue;
		// cerr << u << " " << v << "||\n";
		int newU = ((u*b)/a);
		int newV = ((v*b)/a);

		if(newU*newU + newV*newV == b*b)
		{
			if(a != b)
			{
				resp += 4;
			}
			else
			{
				resp += 2;
			}
		}
	}

	cout << resp << "\n";
}	