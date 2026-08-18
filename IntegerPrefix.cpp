#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	string s; cin >> s;

	int resp = -1;

	int id = 0;
	string out = "";
	while(id < s.size() && '0' <= s[id] && s[id] <= '9')
	{
		out += s[id];
		id++;
	}

	if(out.size() == 0) cout << "-1\n";
	else cout << out << "\n";
}