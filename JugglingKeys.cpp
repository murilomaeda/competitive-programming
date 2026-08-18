#include<bits/stdc++.h>
#define int long long
using namespace std;


struct node
{
	int lz,sum; 

	node(int lz = 0, int sum = 0) : lz(lz), sum(sum) {}
};

struct SEG
{
	vector<int> E,D;
	vector<node> seg;

	int create()
	{
		seg.push_back(node());
		E.push_back(0);
		D.push_back(0);
		return seg.size() - 1;
	}

	int getE(int pos)
	{
		if(E[pos] == 0) E[pos] = create();
		return E[pos];
	} 

	int getD(int pos)
	{
		if(D[pos] == 0) D[pos] = create();
		return D[pos];
	}

	void refresh(int pos, int ini, int fim)
	{
		int num = seg[pos].lz;
		seg[pos].lz = 0;

		seg[pos].sum += (fim - ini + 1)*num;

		if(ini == fim) return;
		int e = getE(pos), d = getD(pos);

		seg[e].lz += num;
		seg[d].lz += num;
	}

	void update(int pos, int ini, int fim, int p, int q, int val)
	{
		refresh(pos,ini,fim);
		if(p > fim || q < ini) return;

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

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);


	int N,K,Q; cin >> N >> K >> Q;

	SEG seg;

	seg.create(); seg.create();

	seg.update(1,0,1e9,0,1e9,N);

	vector<array<int,3>> v(Q + 1);
	vector<pair<array<int,3>,array<int,3>>> eventos;
	for(int i = 1; i <= Q; i++)
	{	
		cin >> v[i][0] >> v[i][1] >> v[i][2];

		seg.update(1,0,1e9,v[i][1],v[i][2],-1);
		eventos.push_back({{v[i][1],1,i},v[i]});
		eventos.push_back({{v[i][2],2,i},v[i]});
	}	

	sort(eventos.begin(),eventos.end());


	vector<int> chave(N + 1);
	string s(Q,'0');
	bool dah = true;
	for(auto [a,b] : eventos)
	{
		// cerr << a[2] << " " << a[1] << " " << seg.query(1,0,1e9,b[2]) << "||\n";
		if(a[1] == 1)
		{	
			int val = seg.query(1,0,1e9,b[2]);
			if(val == 0) {K--; s[a[2]-1] = '1'; chave[b[0]] = 1;}
			else s[a[2] - 1] = '0';
		}
		else
		{
			if(chave[b[0]]) K++;
			chave[b[0]] = 0;
		}
		if(K < 0) dah = false;
	}

	if(!dah) cout << "impossible\n";
	else cout << s << "\n";
}