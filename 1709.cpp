#include<bits/stdc++.h>
using namespace std;

bool check(vector<int>& a, vector<int>& b)
{
	for(int i = 1; i < a.size() - 1; i++)
	{	
		if(a[i] > a[i + 1]) return false;
		if(b[i] > b[i + 1]) return false;
		if(a[i] > b[i]) return false;
	}
	if(a.back() > b.back()) return false;
	return true;
}

void b_sort(vector<pair<int,int>>& op, vector<int>& v, int type)
{
	while(!is_sorted(v.begin(),v.end()))
	{
		for(int i = 1; i < v.size() - 1; i++)
		{
			if(v[i] > v[i + 1]) 
			{
				op.push_back({type,i});
				swap(v[i],v[i + 1]);
			}
		}
	}
}

void solve()
{
	int N; cin >> N;
	vector<int> a(N + 1),b(N + 1);

	for(int i = 1; i <= N; i++)
		cin >> a[i];

	for(int i = 1; i <= N; i++)
		cin >> b[i];

	vector<pair<int,int>> resp;

	while(!check(a,b))
	{
		b_sort(resp,a,1);
		b_sort(resp,b,2);

		for(int i = 1; i <= N; i++)
		{
			if(a[i] > b[i])
			{
				swap(a[i],b[i]);
				resp.push_back({3,i});
			}
		}
	}

	cout << resp.size() << "\n";
	for(auto [type,i] : resp)
	{
		cout << type << " " << i << "\n";
	}
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}