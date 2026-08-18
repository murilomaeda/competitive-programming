#include<bits/stdc++.h>
using namespace std;

void solve()
{
	string s; cin >> s;

	stack<char> st;
	for(int i = 0; i < s.size(); i++)
	{
		if(s[i] == ')')
		{
			if(st.empty() or st.top() != '(') {cout << "N\n"; return;}
			else st.pop();
		}
		else if(s[i] == ']')
		{
			if(st.empty() or st.top() != '[') {cout << "N\n"; return;}
			else st.pop();
		}
		else if(s[i] == '}')
		{
			if(st.empty() or st.top() != '{') {cout << "N\n"; return;}
			else st.pop();
		}
		else st.push(s[i]);
	}
	if(st.empty()) cout << "S\n";
	else cout << "N\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}