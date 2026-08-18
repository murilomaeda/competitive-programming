#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e7 + 10;
struct Evento
{
    //0 -> Entrada
    //1 -> Ponto
    //2 -> Saida
    int x,id,type;

    Evento(int a, int b, int c) : x(a), id(b), type(c) { }

    bool operator<(Evento outro)
    {
        if(x == outro.x) return type < outro.type;
        return x < outro.x;
    }
};

struct Ponto
{
    int x,y,val;

    Ponto(int a, int b, int c) : x(a), y(b), val(c) { }
};

struct Retangulo
{
    int y1,y2;

    Retangulo(int a, int b) : y1(a), y2(b) { }
};

vector<int> seg,e,d;

int create()
{
    seg.push_back(0);
    e.push_back(0);
    d.push_back(0);
    return (seg.size() - 1);
}

void update(int pos, int ini, int fim, int id, int val)
{
    if(id > fim || id < ini) return;
    if(ini == fim)
    {
        seg[pos] += val;
        return;
    }

    int m = (ini + fim) >> 1;

    if(id <= m)
    {
        if(e[pos] == 0) {int id = create(); e[pos] = id;}
        update(e[pos],ini,m,id,val);
    }
    else
    {
        if(d[pos] == 0) {int id = create(); d[pos] = id;}
        update(d[pos],m+1,fim,id,val);
    }

    seg[pos] = seg[e[pos]] + seg[d[pos]];
}

int query(int pos, int ini, int fim, int p, int q)
{
    if(pos == 0) return 0;
    if(p > fim || q < ini) return 0;
    if(p <= ini && fim <= q) return seg[pos];

    int m = (ini + fim) >> 1;

    return query(e[pos],ini,m,p,q) + query(d[pos],m+1,fim,p,q);
}

void solve()
{
    seg.clear();
    e.clear();
    d.clear();
    create();
    create();

    vector<Evento> ev;
    vector<Ponto> p;
    vector<Retangulo> ret;
    int n; cin >> n;
    for(int i = 0; i < n; i++)
    {
        int a,b,val; cin >> a >> b >> val;
        a++; b++;
        p.emplace_back(a,b,val);
        ev.emplace_back(a,i,1);
    }

    int r; cin >> r;
    for(int i = 0; i < r; i++)
    {
        int x1,y1,x2,y2; cin >> x1 >> y1 >> x2 >> y2;
        x1++; y1++; x2++; y2++;
        ev.emplace_back(x1,i,0);
        ev.emplace_back(x2,i,2);
        ret.emplace_back(y1,y2);
    }

    sort(ev.begin(), ev.end());
    vector<int> resp(r);
    for(auto cur: ev)
    {
        if(cur.type == 0)
        {
            Retangulo aux = ret[cur.id];
            resp[cur.id] -= (query(1,1,MAXN,aux.y1,aux.y2));
        }
        else if(cur.type == 1)
        {
            Ponto aux = p[cur.id];
            update(1,1,MAXN,aux.y,aux.val);
        }
        else
        {
            Retangulo aux = ret[cur.id];
            resp[cur.id] += query(1,1,MAXN,aux.y1,aux.y2);
        }
    }
    // cerr << resp.size() << "||\n";
    for(int cur: resp) cout << cur << "\n";
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}
