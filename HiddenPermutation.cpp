#include <bits/stdc++.h>
using namespace std;

bool query(int x, int y)
{
	cout << "? " << x+1 << " " << y+1 << endl;
	string resp; cin >> resp;
	return (resp == "YES");
}

void merge_sort(int l, int r, vector<int> &v)
{
	if (r-l+1 <= 1) return;

	int m = (l+r)>>1;
	merge_sort(l, m, v); merge_sort(m+1, r, v);

	int p = l, q = m+1, k = 0; vector<int> aux(r-l+1);
	while (p <= m && q <= r)
	{
		if (query(v[p],v[q])) aux[k++] = v[p++];
		else aux[k++] = v[q++];
	}
	while (p <= m) aux[k++] = v[p++];
	while (q <= r) aux[k++] = v[q++];

	for (int i = 0; i < k; i++) v[l+i] = aux[i];
}

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int N; cin >> N;
	vector<int> v(N); iota(v.begin(), v.end(), 0);
	stable_sort(v.begin(), v.end(), query);
	vector<int> resp(N); for (int i = 0; i < N; i++) resp[v[i]] = i+1;
	cout << "! "; for (auto x : resp) cout << x << " "; cout << endl;
}