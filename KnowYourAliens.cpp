#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	string s; cin >> s;

	vector<int> roots;

	for(int i = 1; i < s.size(); i++)
	{
		int real = (i + 1)*2;
		if(s[i] != s[i - 1]) roots.push_back(real - 1);
	}

	vector<int> coef; coef.push_back(1);

	for(int i = 0; i < roots.size(); i++)
	{
		int aux = coef.back();
		for(int j = coef.size() - 1; j >= 1; j--)
		{
			coef[j] -= roots[i]*coef[j - 1];
		}
		coef.push_back(-roots[i]*aux);
	}

	int sum = 0;

	for(int x : coef) sum += x;

	if((sum > 0 && s[0] == 'A') or (sum < 0 && s[0] == 'H'))
	{
		for(int i = 0; i < coef.size(); i++) coef[i] *= -1;
	}
	
	int deg = 0;
	if(!roots.empty()) deg = roots.size();
	cout << deg << "\n";

	for(int i = 0; i < coef.size(); i++)
	{
		cout << coef[i];
		if(i != coef.size() - 1) cout << " ";
	}
}