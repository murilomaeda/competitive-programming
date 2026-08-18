#include<bits/stdc++.h>
// #define int long long
const long long INF = 1e18 + 1;
using namespace std;

struct node
{
	long long sum;
	int lz;

	node(long long sum = 0, int lz = 0) : sum(sum), lz(lz) {}
};

struct SEG
{
	vector<int> e,d,l;
	vector<array<int,30>> lin;
	vector<node> seg; 

	int create()
	{
		e.push_back(0);
		d.push_back(0);
		l.push_back(0);
		seg.push_back(node());
		return seg.size() - 1;
	}

	int createLin()
	{
		lin.push_back(array<int,30>);
		return lin.size() - 1;
	}

	int getLin(int pos)
	{
		if(l[pos] == 0) l[pos] = createLin();
		return l[pos];
	}

	int getE(int pos)
	{
		if(e[pos] == 0) e[pos] = create();
		return e[pos];
	}

	int getD(int pos)
	{
		if(d[pos] == 0) d[pos] = create();
		return d[pos];
	}

	void refresh(int pos, long long ini, long long fim)
	{
		if(seg[pos].lz == 0) return;
		int num = seg[pos].lz; seg[pos].lz = 0;

		if(num == 1) seg[pos].sum = fim - ini + 1;
		else if(num == 2) seg[pos].sum = 0;
		else if(num == 3) seg[pos].sum = fim - ini + 1 - seg[pos].sum;

		if(ini == fim) return;

		if(fim - ini + 1 <= 30)
		{
			int id = getLin(l[pos]);
			for(int i = 0; i < fim - ini + 1; i++)
			{
				if(num == 1) lin[id][i] = 1;
				if(num == 2) lin[id][i] = 0;
				if(num == 3) lin[id][i] ^= 1;
			}
			return;
		}


		int e = getE(pos), d = getD(pos);

		if(num == 3)
		{
			if(seg[e].lz == 1) seg[e].lz = 2;
			else if(seg[e].lz == 2) seg[e].lz = 1;
			else if(seg[e].lz == 3) seg[e].lz = 0;
			else if(seg[e].lz == 0) seg[e].lz = 3;

			if(seg[d].lz == 1) seg[d].lz = 2;
			else if(seg[d].lz == 2) seg[d].lz = 1;
			else if(seg[d].lz == 3) seg[d].lz = 0;
			else if(seg[d].lz == 0) seg[d].lz = 3;
		}
		else
		{
			seg[e].lz = num;
			seg[d].lz = num;
		}
	}

	void update(int pos, long long ini, long long fim, long long p, long long q, int val)
	{
		refresh(pos,ini,fim);

		if(p > fim || q < ini) return;

		if(p <= ini && fim <= q) 
		{
			if(val == 3) 
			{
				if(seg[pos].lz == 1) seg[pos].lz = 2;
				else if(seg[pos].lz == 2) seg[pos].lz = 1;
				else if(seg[pos].lz == 3) seg[pos].lz = 0;
				else if(seg[pos].lz == 0) seg[pos].lz = 3;
			}
			else
			{
				seg[pos].lz = val;
			}
			refresh(pos,ini,fim);
			return;
		}

		int e = getE(pos), d = getD(pos);
		long long m = (ini + fim)/2;

		update(e,ini,m,p,q,val);
		update(d,m+1,fim,p,q,val);

		seg[pos].sum = seg[e].sum + seg[d].sum;
	}

	long long MEX(int pos, long long ini, long long fim)
	{
		refresh(pos,ini,fim);
		if(seg[pos].sum == fim - ini + 1) return -1;
		if(ini == fim) return ini;

		int E = e[pos], D = d[pos];
		long long m = (ini + fim)/2;
		long long aux = MEX(E,ini,m);
		if(aux != -1) return aux;
		return MEX(D,m+1,fim);
	}
};


int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	SEG seg = SEG();

	seg.create(); seg.create();

	vector<array<long long,3>> queries(N + 1);
	long long inf = INF, sup = 0;
	for(int i = 1; i <= N; i++)
	{

		cin >> queries[i][0] >> queries[i][1] >> queries[i][2];

		inf = min(inf,queries[i][1]);
		sup = max(sup,queries[i][2]);
	}

	for(int i = 1; i <= N; i++)
	{
		long long type = queries[i][0];
		long long l = queries[i][1], r = queries[i][2];

		if(inf != 1) {cout << "1\n"; continue;}

		seg.update(1,1,sup + 2,l,r,type);

		cout << seg.MEX(1,1,sup + 2) << "\n";

	}
}