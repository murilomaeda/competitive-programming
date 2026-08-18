#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int K; cin >> K;	
	string s; cin >> s;

	if(K == 2)
	{
		int resp = s.size();

		int op1 = 0;
		for(int i = 0; i < s.size(); i++)
		{
			int cur;
			if(i%2 == 0) cur = 0;
			else cur = 1;

			if(s[i] - '0' != cur) op1++;
		}

		int op2 = 0;
		for(int i = 0; i < s.size(); i++)
		{
			int cur;
			if(i%2 == 0) cur = 1;
			else cur = 0;

			if(s[i] - '0' != cur) op2++;
		}

		resp = min(op1,op2);
		cout << resp << " ";
		for(int i = 0; i < s.size(); i++)
		{
			if(i%2 == 0)
			{
				if(resp == op1) cout << '0';
				else cout << "1";
			}
			else
			{
				if(resp == op1) cout << '1';
				else cout << "0";
			}
		}
		cout << "\n";
		return 0;
	}

	int resp = 0;
	int cur = 1;
	for(int i = 1; i < s.size(); i++)
	{
		if(s[i] == s[i - 1]) cur++;
		else cur = 1;

		int at = s[i] - '0';

		if(cur %K == 0)
		{
			if(i < s.size() - 1 and s[i] != s[i + 1])
			{
				s[i - 1] = (1 - at) + '0';
			}
			else
				s[i] = (1 - at) + '0';
			resp++;
		}
	}

	cout << resp << " " << s << "\n";
}