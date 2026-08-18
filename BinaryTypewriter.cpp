#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;

	string s; cin >> s;

	s = "0" + s;
	int resp = 0;
	int first = N + 1;
	int dif = 0;
	for(int i = 1; i < s.size(); i++)
	{
		if(s[i] != s[i-1])
		{
			resp += 2;
			
			dif++;
		}
		else
			resp++;
	}

	if(dif >= 3) resp -= 2;
	else if(dif == 2) resp--;
	cout << resp << "\n";


}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}