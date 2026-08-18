#include<bits/stdc++.h>
using namespace std;

bool isValid(string s)
{
	int hCnt = 0;
	int sum = 0;
	int id = 10;
	for(int i = 0; i < s.size(); i++)
	{
		if(s[i] == '-')
		{
			hCnt++;
			if(i == s.size() - 1) return false;
			if(i == 0) return false;
			if(s[i - 1] == s[i]) return false;
		}
		else
		{
			int val = 0;
			if(s[i] == 'X')
				val = 10;
			else
				val = s[i] - '0';
			sum += val*id;
			id--;
		}
		if(s[i] == 'X' && i != s.size() - 1) return false;
	}
	if(s.size() - hCnt != 10) return false;
	if(hCnt == 3 && s[s.size() - 2] != '-') return false; 
	if(sum%11 == 0) return true;
	else return false;
}

string addDig(string s)
{
	int sum = 0;
	int id = 1;
	for(int i = 0; i < s.size() - 1; i++)
	{
		if(s[i] != '-')
		{
			int val = 0;
			if(s[i] == 'X')
				val = 10;
			else
				val = s[i] - '0';
			
			if(id%2 == 1)
				sum += val;
			else
				sum += val*3;
			id++;
		}
	}
	// cerr << sum << " " << id << "||\n";
	char dig;
	dig = '0' + (10 - sum%10)%10;
	string aux = s.substr(0,s.size() - 1) + dig;
	return aux; 
}

void solve()
{
	string s; cin >> s;

	if(!isValid(s)) cout << "invalid\n";
	else
	{
		s = "978-" + s;
		cout << addDig(s) << "\n";
	}
}

int main()
{
	int T; cin >> T;

	while(T--)
		solve();
}