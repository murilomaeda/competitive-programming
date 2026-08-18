#include<bits/stdc++.h>
#define int long long
using namespace std;

int merge_sort(int ini, int fim, vector<int> &v)
{
	int cnt = 0;
	if(ini == fim) return 0;

	int m = (ini + fim)/2;
	cnt += merge_sort(ini,m,v);
	cnt += merge_sort(m + 1, fim,v);

	int left = 0, right = 0, id = ini;

	vector<int> l,r;
	for(int i = ini; i <= m; i++) l.push_back(v[i]);
	for(int i = m + 1; i <= fim; i++) r.push_back(v[i]);

	while(left < l.size() && right < r.size())
	{
		if(l[left] < r[right]){v[id] = l[left]; left++; cnt += right;}
		else{v[id] = r[right]; right++;}
		id++;
	}

	while(left < l.size()) {v[id] = l[left]; left++; id++; cnt += right;}

	while(right < r.size()) {v[id] = r[right]; right++; id++;}

	return cnt;
}

void solve()
{
	int N; cin >> N;

	vector<int> v(N), even, odd;
	for(int i = 0; i < N; i++)
	{
		cin >> v[i];
		if(i%2 == 0) even.push_back(v[i]);
		else odd.push_back(v[i]);
	}

	int inv = merge_sort(0,even.size() - 1,even) + merge_sort(0,odd.size() - 1,odd);

	sort(odd.begin(),odd.end(),greater<int>());
	sort(even.begin(),even.end(),greater<int>());

	vector<int> resp;
	for(int i = 0; i < N; i++)
	{
		if(i%2 == 0) {resp.push_back(even.back()); even.pop_back();}
		else {resp.push_back(odd.back()); odd.pop_back();}
	}

	if(inv%2 == 1) swap(resp[N - 1], resp[N - 3]);
	for(int x : resp) cout << x << " ";

	cout << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);
	int T; cin >> T;

	while(T--)
		solve();
}