#include<bits/stdc++.h>
using namespace std;

bool check(int m, vector<int>& v, string& s, int K)
{
	for(int i = 1; i < v.size(); i++)
	{
		// cerr << i << " " << K << " <-----||\n";
		if(v[i] <= m) continue;
		if(s[i - 1] == 'B')
		{
			K--;
			int last = v.size();
			for(int j = i + 1; j < v.size(); j++)
			{
				if(s[j - 1] == 'B') continue;

				if(v[j] > m) 
				{
					last = j;
					break;
				}
			
			}
			i = last - 1;
		}
	}

	if(K >= 0) return true;
	return false;
}

void solve()
{
	int N,K; cin >> N >> K;

	string s; cin >> s;

	vector<int> v(N + 1);
	for(int i = 1; i <= N; i++) cin >> v[i];
	vector<int> aux = v;
	sort(aux.begin(),aux.end());

	int l = 0, r = N; 

	while(l < r)
	{
		int m = (l + r)/2;
		// cerr << aux[m] << "||\n";
		if(check(aux[m],v,s,K)) r = m;
		else l = m + 1;
	}

	cout << aux[r] << "\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}