#include<bits/stdc++.h>
using namespace std;

vector<int> slowsort(vector<int>& v)
{
	if(v.size() == 1) return v;
	int m = v.size()/2;
	vector<int> l,r;

	for(int i = 0; i < m; i++) l.push_back(v[i]);
	for(int i = m; i < v.size(); i++) r.push_back(v[i]);

	l = slowsort(l);
	r = slowsort(r);

	for(int x : r) l.push_back(x);
	if(l[m - 1] > l.back()) swap(l[m-1],l[l.size() - 1]);

	int aux = l.back(); l.pop_back();
	l = slowsort(l); l.push_back(aux);

	return l;	
}

int main()
{
	int N; cin >> N;

	vector<int> v(N );
	for(int i = 0; i < N; i++) cin >> v[i];
	v = slowsort(v);

	for(int x : v) cout << x << " "; 
}