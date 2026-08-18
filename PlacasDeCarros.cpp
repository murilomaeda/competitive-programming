#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	string s; cin >> s;

	if(s.size() == 8)
	{
		if('A' <= s[0] && s[0] <= 'Z' && 'A' <= s[1] && s[1] <= 'Z' && 'A' <= s[2] && s[2] <= 'Z' && s[3] == '-' && '0' <= s[7] && s[7] <= '9' && '0' <= s[6] && s[6] <= '9' && '0' <= s[5] && s[5] <= '9' && '0' <= s[4] && s[4] <= '9')
			cout << "1\n";
		else
			cout << "0\n";
	}
	else if(s.size() == 7)
	{
		if('A' <= s[0] && s[0] <= 'Z' && 'A' <= s[1] && s[1] <= 'Z' && 'A' <= s[2] && s[2] <= 'Z' && '0' <= s[3] && s[3] <= '9' && 'A' <= s[4] && s[4] <= 'Z' && '0' <= s[5] && s[5] <= '9' && '0' <= s[6] && s[6] <= '9')
			cout << "2\n";
		else
			cout << "0\n";
	}
	else
	{
		cout << "0\n";
	}
}