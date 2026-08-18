#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e6 + 10;

struct seg
{
    int seg[MAXN*4];

    void update(int pos, int ini, int fim, int id, int val)
    {
        if(id > fim || id < ini)
            return;

        if(ini == fim)
        {
            seg[pos] += val;
            return;
        }

        int m = (ini + fim)/2;
        int e = pos*2, d = (pos*2) + 1;

        update(e, ini, m, id, val);
        update(d, m + 1, fim, id ,val);

        seg[pos] = seg[e] + seg[d];
    }

    int query(int pos, int ini, int fim, int p , int q)
    {
        if(p > fim || q < ini)
            return 0;

        if(p <= ini && fim <= q)
            return seg[pos];

        int m = (ini + fim)/2;
        int e = pos*2, d = pos*2 + 1;

        return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
    }
};

seg smin,smax;
int respMX = 0, respMN = 0;
int val[MAXN], sub[MAXN], removed[MAXN];
vector<int> grafo[MAXN], upmx, upmn;

void dfsInit(int v, int p)
{
    sub[v] = 1;
    for(int viz : grafo[v])
    {
        if(viz == p || removed[viz]) continue;

        dfsInit(viz,v);

        sub[v] += sub[viz];
    }
}

int FindCentroid(int v, int p, int sz)
{
    for(int viz : grafo[v])
    {
        if(viz == p || removed[viz]) continue;

        if(sub[viz] > sz/2) return FindCentroid(viz,v,sz);
    }

    return v;
}

void dfsCalc(int v, int p, int mx, int mn, int type)
{
    mn = min(val[v],mn);
    mx = max(val[v],mx);


    if(type == 1)
    {
        upmx.push_back()
    }

    if(type == 2)
    {
        smin.update(1,1,MAXN,mn,-1);
        smax.update(1,1,MAXN,mx,-1);
    }

    for(int viz : grafo[v])
    {
        if(viz == p || removed[viz]) continue;

        dfsCalc(viz,v,mx,mn,type);
    }

}

void Decompose(int v)
{
    dfsInit(v,v);

    int Centroid = FindCentroid(v,v,sub[v]);
    removed[Centroid] = 1;

    // cerr << Centroid << "||\n";


    for(int viz : grafo[Centroid])
    {
        if(removed[viz]) continue;

        dfsCalc(viz,Centroid,val[Centroid],val[Centroid],1);
    }

    cerr << Centroid << "<\n";
    for(int viz : grafo[Centroid])
    {
        if(removed[viz]) continue;

        dfsCalc(viz,Centroid,val[Centroid],val[Centroid],2);
    }

    for(int viz : grafo[Centroid])
    {
        if(removed[viz]) continue;
        Decompose(viz);
    }
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;

    for(int i = 1; i <= n; i++)
        cin >> val[i];

    for(int i = 1; i < n; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    Decompose(1);

    cerr << respMX << " " << respMN << "||\n";

    cout << respMX - respMN;
}
