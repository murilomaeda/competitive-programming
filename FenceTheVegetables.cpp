#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#define ff first
#define ss second
#define int long long
using namespace std;


struct node
{
    int lz, sum;

    node(int a = 0, int b = 0) : lz(a), sum(b) { }

    node operator+ (node outro)
    {
        node resp;
        resp.lz = 0;
        resp.sum = sum + outro.sum;
        return resp;
    }
};

int test[4];

class SparseSeg
{
    public:
        int create(void)
        {
            seg.emplace_back(0, 0);
            e.emplace_back(0);
            d.emplace_back(0);
            return (seg.size() - 1);
        }

        int getE(int pos)
        {
            if(e[pos] == 0) {int aux = create(); e[pos] = aux;}
            return e[pos];
        }

        int getD(int pos)
        {
            if(d[pos] == 0) {int aux = create(); d[pos] = aux;}
            return d[pos];
        }

        void setUp()
        {
            cout << test[5];
            create();
            create();
        }

        void refresh(int pos, int ini, int fim)
        {
            if(seg[pos].lz == 0) return;

            int num = seg[pos].lz; seg[pos].lz = 0;

            seg[pos].sum += (fim - ini + 1)*num;

            if(ini == fim) return;

            seg[getE(pos)].lz += num;
            seg[getD(pos)].lz += num;
        }

        void update(int pos, int ini, int fim, int p, int q)
        {
            refresh(pos, ini, fim);

            if(p > fim || q < ini) return;
            if(p <= ini && fim <= q)
            {
                seg[pos].lz += 1;
                refresh(pos, ini, fim);
                return;
            }

            int m = (ini + fim) >> 1;
            update(getE(pos), ini, m, p, q);
            update(getD(pos), m+1, fim, p, q);

            seg[pos] = seg[getE(pos)] + seg[getD(pos)];
        }

        int query(int pos, int ini, int fim, int id)
        {
            refresh(pos, ini, fim);

            if(id < ini || id > fim || pos == 0) return 0;
            if(ini == fim) {return seg[pos].sum;}

            int m = (ini + fim) >> 1;

            return query(e[pos], ini, m, id) + query(d[pos], m + 1, fim, id);
        }

    protected:
        vector<int> e, d;
        vector<node> seg;
};

struct Evento
{
    //0 -> planta
    //1 -> linha
    int x, y1, y2, id, type;

    Evento(int a = 0, int b = 0, int c = 0, int d = 0, int e = 0) : type(e), x(a), y1(b), y2(c), id(d) { }

    bool operator<(Evento outro)
    {
        if(x == outro.x) return type <= outro.type;
        return x < outro.x;
    }
};

// const int MAXN = 1e5 + 10;

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    SparseSeg line; line.setUp();

    vector<Evento> ev;
    int p, v; cin >> p >> v;
    for(int i = 1; i <= p; i++)
    {
        int x, y; cin >> x >> y;
        ev.emplace_back(x, y, 0, i, 0);
    }

    pair<int, int> ant; ant.ff = INF; ant.ss = INF;
    pair<int,int> prim; prim.ff = INF; prim.ss = INF;
    for(int i = 1; i <= v; i++)
    {
        int x, y; cin >> x >> y;
        if(i == 1) {prim.ff = x; prim.ss = y;}

        if(x == ant.ff) ev.emplace_back(x,min(y,ant.ss),max(y,ant.ss),0,1);

        ant.ff = x;
        ant.ss = y;
    }
    if(ant.ff == prim.ff) ev.emplace_back(ant.ff, min(prim.ss,ant.ss), max(prim.ss,ant.ss), 0 ,1);

    sort(ev.begin(), ev.end());
    int lost = 0;
    for(Evento cur: ev)
    {
        if(cur.type == 0)
        {
            int aux = line.query(1,-INF,INF,cur.y1);
            if(aux%2 == 0) {lost += cur.id;}
        }
        else
        {
            line.update(1,-INF,INF,cur.y1 ,cur.y2 - 1);
        }
    }

    cout << lost << "\n";

}
