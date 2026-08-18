#include<bits/stdc++.h>
using namespace std;

const int MAXN =3e5 + 10;

int seg[MAXN*4];

void build(int pos, int ini, int fim)
{
	if(ini == fim) 
	{
		seg[pos] = 1;
		return;
	}

	int e = pos*2, d = pos*2 + 1;
	int m = (ini + fim)/2;

	build(e,ini,m);
	build(d,m+1,fim);

	seg[pos] = seg[e] + seg[d];
}

void update(int pos, int ini, int fim ,int id, int val)
{
	if(id > fim || id < ini) return;

	if(ini == fim) 
	{
		seg[pos] = val;
		return;
	}

	int e = pos*2 ,d = pos*2 + 1;
	int m = (ini + fim)/2;

	update(e,ini,m,id,val);
	update(d,m+1,fim,id,val);

	seg[pos] = seg[e] + seg[d];
}


int query(int pos, int ini, int fim, int p, int q)
{
	if(p > fim || q < ini) return 0;

	if(p <= ini && fim <= q) return seg[pos];

	int e = pos*2, d = pos*2 + 1;
	int m = (ini + fim)/2;

	return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}

bool cmp(array<int,4> a, array<int,4> b)
{
	if(a[1] == b[1]) return a[0] < b[0];
	return a[1] < b[1];
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int Y,N; cin >> Y >> N;
	vector<int> clas(Y + 1);
	vector<pair<int,int>> v(Y + 1);

	for(int i = 1; i <= Y; i++)
	{
		cin >> v[i].first;
		clas[i] = v[i].first;
		v[i].second = i;
	}

	sort(v.begin() + 1, v.end(),greater<pair<int,int>>());

	vector<array<int,4>> queries(N + 1);

	for(int i = 1; i <= N; i++)
	{
		array<int,4> aux;
		cin >> aux[0] >> aux[1] >> aux[2];
		aux[3] = i;
		queries[i] = aux;
	}

	sort(queries.begin() + 1, queries.end(),cmp);

	build(1,1,Y);

	int cur = 0;
	vector<int> resp(N + 1);
	for(int i = 1; i <= N; i++)
	{
		// cerr << queries[i][1] << " " << query(1,1,Y,1,Y) << "      ||\n";
		if(queries[i][1] <= clas[queries[i][0]]) continue;
		if(queries[i][1] == cur)
		{
			resp[queries[i][3]] = query(1,1,Y,queries[i][0] + 1, queries[i][0] + queries[i][2]);
		}
		else
		{
			while(v.size() != 0 && v.back().first < queries[i][1])
			{
				// cerr << v.back().first << " " << v.back().second << "||\n";
				update(1,1,Y,v.back().second,0);
				v.pop_back();
			}
			cur = queries[i][1];
			i--;
		}
	}


	for(int i = 1; i <= N; i++) cout << resp[i] << "\n";
}