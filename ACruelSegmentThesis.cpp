#include<bits/stdc++.h>
#define int long long
using namespace std;

bool cmp(pair<int,int> a, pair<int,int> b)
{
	if(a.first + a.second < b.first + b.second) return true;
	return false;
}

void solve()
{
	int N; cin >> N;

	vector<pair<int,int>> v(N + 1);
	vector<int> psum(N + 1);
	int resp = 0;
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i].first >> v[i].second;
		resp += -v[i].first;
		resp += v[i].second - v[i].first;
	}

	int mxResp = 0;
	sort(v.begin() + 1, v.end(),cmp);
	for(int i = 1; i <= N; i++) 
	{
		// cerr << v[i].first << " " << v[i].second << "||\n";
		psum[i] = psum[i - 1] + (v[i].first + v[i].second);
	}

	if(N%2 == 0) mxResp = resp + psum[N] - psum[N/2];
	else
	{
		for(int i = 1; i <= N; i++)
		{
			cerr << v[i].first << " " << v[i].second << "||\n";
			if(i <= (N + 1)/2)
			{
				mxResp = max(mxResp,resp + psum[N] - psum[(N + 1)/2] + v[i].first);
				// cerr << resp + psum[N] - psum[(N + 1)/2] + v[i].first << "||\n";
			}
			else
			{
				mxResp = max(mxResp,resp + psum[N] - psum[(N + 1)/2 - 1] - (v[i].first + v[i].second) + v[i].first);
				// cerr << resp + psum[N] - psum[(N + 1)/2 - 1] - (v[i].first + v[i].second) + v[i].first << "||\n";
			}
		}
	}


	cout << mxResp << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}