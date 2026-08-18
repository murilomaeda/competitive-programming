#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	string a,b; cin >> a >> b;

	int ini = -1, fim = -1;

	for(int i = 0; i < a.size(); i++)
	{
		if(a[i] != b[i]) {ini = i; break;}
	}

	for(int i = a.size() - 1; i >= 0; i --)
	{
		if(a[i] != b[i]) {fim = i; break;}
	}

	if(ini == -1)
	{
		cout << "YES\n";
	}
	else
	{
		string c,d,e;
		c = a.substr(0,ini);
		d = a.substr(ini,fim - ini + 1); reverse(d.begin(),d.end());
		e = a.substr(fim + 1, a.size() - fim - 1);

		string resp = c + d + e;


		if(resp == b) cout << "YES\n";
		else cout << "NO\n";
	}
}