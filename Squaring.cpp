#include<bits/stdc++.h>
#define int long long
using namespace std;

double dif = 1e-8;
bool eq(double a, double b)
{
	if(abs(a-b) < dif) return true;
	return false;
}

void solve()
{
	int N; cin >> N;

	vector<int> exp(N + 1), v(N + 1);
	bool dah = true;
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		if(i != 1 and v[i] == 1 and v[i] < v[i - 1]) dah = false;
	}
	if(!dah)
	{
		cout << "-1\n";
		return;	
	}
	int resp = 0;
	exp[1] = 0;
	for(int i = 2; i <= N; i++)
	{	
		long double add = -1;
		if(v[i - 1] == 1 or v[i] == 1) add = 0;
		else add = exp[i - 1] + log2(log(v[i - 1])) - log2(log(v[i]));

		if(eq(add,floor(add))) add = floor(add);
		else add = ceil(add);

		if((int) add <= 0 ) {exp[i] = 0;}
		else {exp[i] = add;}
		// cout << add << " " << log2(log(v[i - 1])) << " " << log2(log(v[i])) << " " << exp[i - 1] + log2(log(v[i - 1])) - log2(log(v[i])) <<  "||\n";	

		resp += exp[i];
	}
	cout << resp << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}