#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,K; cin >> N >> K;

	string s; cin >> s;
	for(int i = 0; i < s.size() - 1; i++) if(s[i] == 'o' && s[i + 1] == '?') s[i + 1] = '.';
	for(int i = s.size() - 1; i > 0; i--) if(s[i] == 'o' && s[i - 1] == '?') s[i - 1] = '.';

	vector<int> intervals;
	int cur = 0, falta = K;
	for(int i = 0; i < s.size(); i++)
	{
		// cerr << i << " " << cur << "||\n";
		if(s[i] == 'o') falta--;
		if(s[i] == '?') cur++;
		else if(cur != 0) {intervals.push_back(cur); cur = 0;}
	}
	if(cur != 0) intervals.push_back(cur);
	// cerr << falta << "||\n";

	int cap = 0;
	for(int x : intervals) cap += (x + 1)/2;
	// cerr << cap << "\n";
	if(cap == falta)
	{
		int at = 0;
		string resp = s;
		for(int i = 0; i < s.size(); i++)
		{
			// cerr << i << " " << at << " " << intervals[at] << "||\n";
			if(s[i] == '?' && intervals[at]%2 == 1)
			{
				if(i == 0 || resp[i - 1] == '.') resp[i] = 'o';
				else resp[i] = '.';
			}
			else if(s[i] != '?' && (i != 0 && s[i - 1] == '?')) at++;
		}
		cout << resp << "\n";
		return 0;
	}

	if(K == 0) for(int i = 0; i < s.size(); i++) s[i] = '.';
	else if(falta == 0) for(int i = 0; i < s.size(); i++) if(s[i] == '?') s[i] = '.';
	cout << s << "\n";
}