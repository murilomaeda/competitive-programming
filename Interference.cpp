#include<bits/stdc++.h>
using namespace std;
#define int long long

struct node
{
	int lz,sum;

	node(int lz = 0, int sum = 0) : lz(lz), sum(sum) {}
};

struct SEG
{
	vector<int> e,d;
	vector<node> seg;

	int create()
	{
		e.push_back(0);
		d.push_back(0);
		seg.push_back(node());
		return e.size() - 1;
	}

	int getE(int v)
	{
		if(e[v] == 0) return e[v] = create();
		else return e[v];
	}

	int getD(int v)
	{
		if(d[v] == 0) return d[v] = create();
		else return d[v];
	}

	void refresh(int pos, int ini, int fim)
	{
		if(seg[pos].lz == 0) return;

		int num = seg[pos].lz;
		seg[pos].lz = 0;
		seg[pos].sum += (fim - ini + 1)*num;

		int e = getE(pos);
		int d = getD(pos);

		seg[e].lz += num;
		seg[d].lz += num;
	}

	void update(int pos, int ini, int fim, int p, int q, int val)
	{ 
		// cerr << pos << "||\n";
		refresh(pos,ini,fim);
		if(ini > q || fim < p) return;
		if(p <= ini && fim <= q)
		{
			seg[pos].lz += val;
			refresh(pos,ini,fim);
			return;
		}

		int e = getE(pos), d = getD(pos);
		int m = (ini + fim)/2;

		update(e,ini,m,p,q,val);
		update(d,m+1,fim,p,q,val);

		seg[pos].sum = seg[e].sum + seg[d].sum;
	}

	int query(int pos, int ini, int fim, int id)
	{
		refresh(pos,ini,fim);
		if(id > fim || id < ini) return 0;

		if(ini == fim) return seg[pos].sum;

		int e = getE(pos), d = getD(pos);
		int m = (ini + fim)/2;

		return query(e,ini,m,id) + query(d,m+1,fim,id);
	}
};

SEG seg[4];

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,W; cin >> N >> W;

	seg[0].create();
	seg[0].create();

	seg[1].create();
	seg[1].create();

	seg[2].create();
	seg[2].create();

	seg[3].create();
	seg[3].create();

	int bkt = W/4 + 2;

	for(int i = 1; i <= N; i++)
	{
		char type; cin >> type;

		if(type == '!')
		{
			int p,l,a; cin >> p >> l >> a;

			int ini1 = (p + 3)/4, fim1 = (p + l - 1 + 3)/4;
			if(p + 4*(fim1 - ini1) > (p + l - 1)) fim1--;
			int ini2 = (p + 2 + 3)/4, fim2 = (p + l - 1 + 3)/4;
			if(p + 2 + 4*(fim2 - ini2) > (p + l - 1)) fim2--;

			seg[p%4].update(1,1,bkt,ini1,fim1,a);
			// cerr << ini1 << " " << fim1 << "||\n";
			seg[(p+2)%4].update(1,1,bkt,ini2,fim2,-a);
			// cerr << ini2 << " " << fim2 << "||\n\n";

			// for(int i = 1; i <= W; i++)
			// {
			// 	cout << seg[i%4].query(1,1,bkt,(i + 3)/4) << "||\n";
			// }
			// cout << "\n";
		}
		else
		{
			int val; cin >> val;
			cout << seg[val%4].query(1,1,bkt,(val + 3)/4) << "\n";
		}
	}
}