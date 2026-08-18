#include<bits/stdc++.h>
using namespace std;

void solve()
{
	string s; cin >> s;

	vector<int> psum(s.size());
	if(s[0] == 'B') psum[0] = 1;
	else psum[0] = -1;

	for(int i = 1; i < s.size(); i++)
	{
		int aux; 
		if(s[i] == 'B') aux = 1;
		else aux = -1;
		psum[i] = psum[i - 1] + aux; 
	}

	vector<int> msuf(s.size());
	msuf[s.size() - 1] = psum[s.size() - 1];
	for(int i = s.size() - 2; i >= 0; i--)
	{
		msuf[i] = min(msuf[i + 1],psum[i]);
	}

	int resp = -1;
	for(int i = 0; i < s.size() - 1; i++)
	{
		if(msuf[i + 1] - psum[i] >= 0) 
		{
			resp = i + 1;
			break;
		}
	}

	if(msuf[0] >= 0) resp = 0;

	cout << resp << "\n";
}

int main()
{
	cin.tie()->sync_with_stdio(0);

	int T; cin >> T;

	while(T--) solve();
}