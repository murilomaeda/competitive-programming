#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	string s; cin >> s;

	string resp = "";
	string o = ".-.-";
	string k = ".-";
	for(int i = 0; i < s.size(); i++)
	{	
		if(s[i] == 'O') {resp += o;}
		else if(s[i] == 'K') {resp += k;}
	}

	cout << resp << "\n";
}