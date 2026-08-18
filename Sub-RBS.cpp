#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;

	string s; cin >> s;

	int resp = -1;
	int abre = 0;
	for(int i = 0; i < s.size(); i++) if(s[i] == '(') 
		abre++;
	int aux = 0;
	for(int i = 0; i < s.size(); i++)
	{
		if(s[i] == '(') abre--;
		if(s[i] == ')')
		{
			if(abre >= 2) resp = max(resp, (int)s.size() - 2);
		}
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