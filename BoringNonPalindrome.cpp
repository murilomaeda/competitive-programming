#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	string s; cin >> s;

	bool palindrome = true;

	for(int i = 0; i < s.size(); i++)
	{
		if(s[i] != s[s.size() - i - 1]) palindrome = false;
	}

	if(palindrome) cout << s << "\n";
	else
	{
		
	}
}