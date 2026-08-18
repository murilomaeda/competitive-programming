#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 2e5 + 10;
int seg[MAXN*4];
 
 
void update(int pos, int ini, int fim, int id, int val)
{
	if(id < ini || fim < id) return;
	if(ini == fim) {seg[pos] += val; return;}
 
	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;
 
	update(e,ini,m,id,val);
	update(d,m+1,fim,id,val);
 
	seg[pos] = seg[e] + seg[d];
}
 
int query(int pos, int ini, int fim, int p, int q)
{
	if(p > fim || q < ini) return 0;
 
	if(p <= ini && fim <= q) return seg[pos];
 
	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;
 
	return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}

int sd(int x)
{
	int resp = 0;
	while(x > 0)
	{
		resp += x%10;
		x -= x%10;
		x/=10;
	}
	return resp;
}
 
 
void solve()
{
    int N,Q; cin >> N >> Q;
 
    vector<int> v(N + 1);
 
    for(int i = 1; i <= N; i++) cin >> v[i];
 
    while(Q--)
    {
    	int type; cin >> type;
 
    	if(type == 1)
    	{
    		int l,r; cin >> l >> r;
 
    		update(1,1,N,l,1);
    		update(1,1,N,r + 1,-1);
    	}
    	else
    	{
    		int x; cin >> x;
    		int marc = query(1,1,N,1,x);
    		if(v[x]%10 == v[x]) cout << v[x] << "\n";
    		else
    		{
    			int cnt = 0;
    			while(marc and v[x]%10 != v[x]) {v[x] = sd(v[x]); marc--; cnt++;}
    			update(1,1,N,x,-cnt);
    			update(1,1,N,x+1,cnt);
    			cout << v[x] << "\n";
    		}
    	}
    }

    for(int i = 1; i <= 4*N; i++) seg[i] = 0;
}
 
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}