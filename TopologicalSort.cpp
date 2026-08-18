#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

struct node
{
    int lz, mn, right;

    node(int lz = 0, int mn = 0, int right = 0) : lz(lz), mn(mn), right(right) {}

    node operator+(node outro)
    {
        node resp;

        resp.lz = 0;
        resp.mn = min(mn,outro.mn);
        if(mn == outro.mn)
        {
            resp.right = max(outro.right,right);
        }
        else if(mn < outro.mn)
        {
            resp.right = right;
            // cerr << outro.right << " " << right << " " << outro.mn << " " << mn << "  outra coisa\n";
        }
        else
        {
            resp.right = outro.right;
        }
        return resp;
    }
};

struct LazySeg
{
    vector<node> seg;

    LazySeg() : seg(4*MAXN) {}

    void refresh(int pos, int ini, int fim)
    {
        if(seg[pos].lz == 0) return;

        int val = seg[pos].lz;
        seg[pos].lz = 0;
        seg[pos].mn += val;

        int m = (ini + fim)/2;
        int e = pos*2, d = pos*2 + 1;

        if(ini == fim) return;

        seg[e].lz += val;
        seg[d].lz += val;
    }

    void build(int pos, int ini, int fim)
    {
        if(ini == fim)
        {
            seg[pos].mn = ini - 1;
            seg[pos].right = ini;
            return;
        }

        int m = (ini + fim)/2;
        int e = pos*2, d = pos*2 + 1;

        build(e,ini,m);
        build(d,m+1,fim);

        seg[pos] = seg[e] + seg[d];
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

        int m = (ini + fim)/2;
        int e = pos*2, d = pos*2 + 1;

        update(e,ini,m,p,q,val);
        update(d,m+1,fim,p,q,val);

        seg[pos] = seg[e] + seg[d];

        // cerr << ini << " " << fim << " " << seg[pos].mn << " " << seg[pos].right << "||\n";
    }

    pair<int,int> query(int pos, int ini, int fim, int id)
    {
        refresh(pos,ini,fim);

        if(id < ini || id > fim) return {-1,-1};
        if(ini == fim) return {seg[pos].mn, seg[pos].right};

        int m = (ini + fim)/2;
        int e = pos*2, d = pos*2 + 1;

        if(id <= m) return query(e,ini,m,id);
        return query(d,m+1,fim,id);
    }
};

void solve()
{
    int N,M; cin >> N >> M;

    vector<vector<int>> remove(N + 1);
    vector<int> resp;

    LazySeg seg;
    seg.build(1,1,N);

    for(int i = 1; i <= M; i++)
    {
        int a,b; cin >> a >> b;

        remove[a].push_back(b);

        seg.update(1,1,N,b,b,-1);

        // cerr << seg.query(1,1,N,3).first << "\n";
    }

    while(resp.size() < N)
    {
        // pair<int,int> raiz = seg.query(1,1,N,1);
        int cur = seg.seg[1].right;

        // cerr << seg.query(1,1,N,2).second  <<  "||\n";
        // cerr << "\nunga\n";
        seg.update(1,1,N,cur + 1, N, -1);

        for(int b : remove[cur])
        {
            seg.update(1,1,N,b,b,1);
        }

        seg.update(1,1,N,cur,cur,N + 1);


        resp.push_back(cur);
    }

    for(int cur : resp)
    {
        cout << cur << " ";
    }

    cout << "\n";

}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
