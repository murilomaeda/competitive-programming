#include<bits/stdc++.h>
using namespace std;

int score(int x)
{
	if(x < 11) return x;
	return 10;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	multiset<int> disp;

	for(int i = 1; i <= 13; i++)
	{
		for(int j = 1; j <= 4; j++)
			disp.insert(i);
	}

	int J = 0, M = 0;

	int a,b; cin >> a >> b;
	J += score(a) + score(b);
	disp.erase(disp.find(a));
	disp.erase(disp.find(b));
	cin >> a >> b;
	M += score(a) + score(b);
	disp.erase(disp.find(a));
	disp.erase(disp.find(b));

	for(int i = 1; i <= N; i++)
	{
		int x; cin >> x;

		J += score(x);
		M += score(x);

		disp.erase(disp.find(x));
	}

	int resp = -1;
	while(!disp.empty())
	{
		int cur = *disp.begin(); disp.erase(disp.begin());
		cur = score(cur);
		if(J + cur > 23 && M + cur <= 23) 
		{
			resp = cur;
			break;
		}

		if(M + cur == 23)
		{
			resp = cur;
			break;
		}
	}

	cout << resp << "\n";
}