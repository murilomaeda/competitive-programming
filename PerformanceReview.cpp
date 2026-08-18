#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 1e5 + 10;

vector<int> emp[MAXN];
int menor[MAXN], v[MAXN], k[MAXN];

struct node
{
    int lz,men;

    node(int lz = 0, int men = INF) : lz(lz), men(men) {}

    node operator+(node outro)
    {
        node resp;
        resp.lz = 0;
        resp.men = min(men,outro.men);
        return resp;
    }
};

node seg[MAXN*4];

void refresh(int pos, int ini, int fim)
{
    int val = seg[pos].lz;
    seg[pos].lz = 0;

    seg[pos].men += val;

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
        seg[pos].men = k[ini] - emp[ini].size();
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
}

int query(int pos, int ini, int fim, int p, int q)
{
    refresh(pos,ini,fim);
    if(p > fim || q < ini) return INF;

    if(p <= ini && fim <= q) return seg[pos].men;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return min(query(e,ini,m,p,q),query(d,m+1,fim,p,q));
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N, M, Q; cin >> N >> M >> Q;
    int A1;

    for(int i = 1; i <= N; i++)
    {
        int aux; cin >> aux;
        emp[0].push_back(aux);
    }
    // cerr << "penis\n";
    A1 = emp[0][0];
    // cerr << A1 << "\n";

    for(int i = 1; i <= M; i++)
    {
        int R; cin >> R;

        for(int j = 1; j <= R; j++)
        {
            int aux; cin >> aux;
            emp[i].push_back(aux);
        }
    }

    for(int i = 0; i <= M; i++)
        sort(emp[i].begin(),emp[i].end());
    for(int i = 0; i <= M; i++)
    {
        int id = lower_bound(emp[i].begin(),emp[i].end(),A1) - emp[i].begin();
        menor[i] = id;

        if(i > 0)
            k[i] = k[i - 1] + menor[i] - emp[i].size();
        else
            k[0] = menor[0];
        // cerr << k[i] << "||\n";
    }


    build(1,1,M);

    for(int i = 1; i <= Q; i++)
    {
        int x,y,z; cin >> x >> y >> z;

        int ant = emp[x][y - 1];

        if(ant < A1 && z > A1)
        {
            update(1,1,M,x,M,-1);
        }
        else if(ant > A1 && z < A1)
        {
            update(1,1,M,x,M,1);
        }
        // cerr << query(1,1,M,1,M) << "||\n";
        if(query(1,1,M,1,M) > 0)
            cout << "1\n";
        else
            cout <<"0\n";
    }
}
