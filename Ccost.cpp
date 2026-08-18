#include<bits/stdc++.h>
using namespace std;

struct Evento
{
    //0 -> Entrada
    //1 -> Ponto
    //2 -> Saida
    int x, type, id;

    Evento(int a, int b, int c) : x(a), type(b), id(c) {}

    bool operator<(Evento outro)
    {
        if(x == outro.x) return type < outro.type;
        return x < outro.x;
    }
};

struct Ponto
{
    int x, y, val;

    Ponto(int a, int b, int c): x(a), y(b), val(c) { }
};

struct Retangulo
{
    int y1, y2, id;

    Retangulo(int a, int b, int c) : y1(a),y2(b), id(c) { }
};

const int MAXN = 1e7+10;
int seg[MAXN*4];

void build(int fim)
{
    for(int i = 1; i <= (2*fim) - 1; i++) seg[i] = 0;
}

void update(int pos, int ini, int fim, int id, int val)
{
    if(id < ini || id > fim) return;
    if(ini == fim)
    {
        // cerr << seg[pos] << "|/|\n";
        seg[pos] += val;
        // cerr << seg[pos] << "||\n";
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = (pos*2) + 1;

    update(e,ini,m,id,val);
    update(d,m+1,fim,id,val);

    seg[pos] = seg[e] + seg[d];
}

int query(int pos, int ini, int fim, int p, int q)
{
    if(p > fim || q < ini) return 0;
    if(p <= ini && fim <= q) return seg[pos];

    int m = (ini + fim)/2;
    int e = pos*2, d = (pos*2) + 1;

    return (query(e,ini,m,p,q) + query(d,m+1,fim,p,q));
}

void solve()
{
    vector<Evento> ev;
    vector<Ponto> p;
    vector<Retangulo> ret;

    int n; cin >> n;
    int high = 0; // ponto mais alto
    for(int i = 0; i < n; i++)
    {
        int a,b,val; cin >> a >> b >> val;
        b++;

        ev.emplace_back(a,1,i);
        p.emplace_back(a,b,val);

        high = max(high,b);
    }

    int r; cin >> r;
    vector<int> resp;
    for(int i = 0; i < r; i++)
    {
        int a,b,c,d; cin >> a >> b >> c >> d;
        b++; d++;

        ev.emplace_back(a,0,i);
        ev.emplace_back(c,2,i);
        ret.emplace_back(b,d,i);
        resp.push_back(0);
        high = max(high,d);
    }

    high += 2;

    sort(ev.begin(),ev.end());
    build(high);

    for(Evento cur: ev)
    {
        if(cur.type == 1)
        {
            Ponto aux = p[cur.id];
            update(1,1,high,aux.y,aux.val);
        }
        else if(cur.type == 0)
        {
            Retangulo aux = ret[cur.id];
            resp[aux.id] = (-1)*query(1,1,high,aux.y1,aux.y2);
        }
        else if(cur.type == 2)
        {
            Retangulo aux = ret[cur.id];
            resp[aux.id] += query(1,1,high,aux.y1,aux.y2);
        }
    }

    for(int x: resp) cout << x << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}
