#include<bits/stdc++.h>
using namespace std;



void solve()
{
	int N,K; cin >> N >> K;

	vector<int> a(N),b(N);
	for(int &x : a) cin >> x;
	for(int &x : b) cin >> x;

	for(int i = 0; i < N; i++)
	{
		int t = min(a[i],b[i]);
		a[i] -= t;
		b[i] -= t;
	}

	int last = a[N - 1];
	for(int i = 0; i < N; i++) swap(a[i],last);

	int resp = 0;
	stack<pair<int,int>> proc;
	for(int i = 0; i < N; i++)
	{
		if(a[i] != 0) proc.push({a[i],i});

		while(!proc.empty() && b[i] > 0)
		{
			pair<int,int> cur = proc.top(); proc.pop();
			int t = min(cur.first,b[i]);
			cur.first -= t;
			b[i] -= t;
			resp = max(resp,i - cur.second + 1);
			if(cur.first > 0) proc.push(cur);
		}
	}

	for(int i = 0; i < N; i++)
	{
		while(!proc.empty() && b[i] > 0)
		{
			pair<int,int> cur = proc.top(); proc.pop();
			int t = min(cur.first,b[i]);
			cur.first -= t;
			b[i] -= t;
			resp = max(resp,N - cur.second + i + 1);
			if(cur.first > 0) proc.push(cur);
		}
	}


	cout << resp + 1 << "\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}