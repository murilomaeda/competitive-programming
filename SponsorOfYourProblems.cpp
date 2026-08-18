#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int l,r; cin >> l >> r;

	vector<int> a,b;

	while(l > 0) 
	{
		a.push_back(l%10);
		l /= 10;
	}
	reverse(a.begin(),a.end());

	while(r > 0)
	{
		b.push_back(r%10);
		r /= 10;
	}
	reverse(b.begin(),b.end());

	int resp = 0;

	for(int i = 0; i < a.size(); i++)
	{
		if(a[i] == b[i]) resp += 2;
		if(b[i] - a[i] == 1) 
		{
			resp++;
			for(int j = i + 1; j < a.size(); j++)
			{
				if(a[j] == 9 and b[j] == 0) resp++;
				else break;
			}
			break;
		}
		if(abs(a[i] - b[i]) >= 2) break;
	}

	cout << resp << "\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}