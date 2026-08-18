#include<bits/stdc++.h>
using namespace std;

int N;
// int cnt = 0;
map<vector<int>,int> marc;
int query(vector<int> id)
{
	if(marc[id]) return marc[id];
	string s(N,'0');
	for(int x : id) s[x - 1] = '1';
	// cnt++;
	// if(cnt > 30) while(1) {cnt++;}
	cout << "? " << s << endl;
	int resp; cin >> resp; marc[id] = resp;
	return resp;
}

int query(int l, int r)
{
	string s;
	for(int i = 1; i < l; i++) s += '0';
	for(int i = l; i <= r; i++) s += '1';
	for(int i = r + 1; i <= N; i++) s += '0';
	// cnt++;
	// if(cnt > 30) while(1) {cnt++;}
	cout << "? " << s << endl;
	int resp; cin >> resp;
	return resp;
}

int searchOddInterval(int l, int r)
{
	if(l == r) return l;
	int m = (l + r)/2;
	if(query(l,m)%2 == 1) return searchOddInterval(l,m);
	else return searchOddInterval(m + 1,r);
}

vector<pair<int,int>> createIntervals(int layer)
{
	if(layer == 0) return {make_pair(1,N)};
	vector<pair<int,int>> ant = createIntervals(layer - 1);
	vector<pair<int,int>> resp;
	for(auto [l,r] : ant)
	{
		if(l == r) {resp.push_back({l,r}); continue;}
		int m = (l + r)/2;
		resp.push_back({l,m});
		resp.push_back({m + 1,r});
	}
	return resp;
}
int main()
{
	// cin.tie(0)->sync_with_stdio(0);
	cin >> N;
	// pair<int,int> resp = findOddInterval(1,N);
	pair<int,int> resp;
	for(int i = 1; i <= 15; i++)
	{
		vector<pair<int,int>> v = createIntervals(i);
		vector<pair<int,int>> aux;
		vector<int> q;
		for(int k = 0; k < v.size(); k+= 2)
		{
			auto [l,r] = v[k];
			for(int j = l; j <= r; j++)
				q.push_back(j);
			aux.push_back(v[k]);
		}

		if(query(q)%2 == 1)
		{
			int l = 0, r = aux.size() - 1;

			while(l < r)
			{
				int m = (l + r)/2;

				vector<int> q2;
				for(int j = 0; j <= m; j++)
				{
					auto [a,b] = aux[j];
					for(int k = a; k <= b; k++)
						q2.push_back(k);
				}
				if(query(q2)%2 == 1) r = m;
				else l = m + 1;
			}
			if(query(v[2*r + 1].first,v[2*r + 1].second)%2 == 1) resp = {searchOddInterval(v[2*r].first,v[2*r].second),searchOddInterval(v[2*r + 1].first,v[2*r + 1].second)};
			else resp = {searchOddInterval(v[2*r - 1].first,v[2*r - 1].second),searchOddInterval(v[2*r].first,v[2*r].second)};
			break;
		}

	}
	cout << "! " << resp.first - 1 << " " << resp.second - 1 << endl;
}