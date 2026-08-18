#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 3e5 + 10;
//valor - anterior
pair<int,int> dp[MAXN];
struct node
{
    int id;

    node(int id = 0) : id(id) {}

    node operator+(node outro)
    {
        node resp = node(id);
        if(dp[outro.id].first > dp[id].first)
            return outro;
        else
            return node(id);
    }
};

node compare(node a, node b)
{
    if(dp[a.id].first > dp[b.id].first) return a;
    return b;
}
node nulo;

struct SEG
{
    vector<node> seg,lz;
    vector<int> e,d;

    int create()
    {
        seg.push_back(node(0));
        lz.push_back(node(0));
        e.push_back(0);
        d.push_back(0);

        return seg.size() - 1;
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

    void refresh(int pos, int ini, int fim)
    {
        if(lz[pos].id == 0) return;

        node num = lz[pos];
        lz[pos] = nulo;

        seg[pos] = num;

        if(ini == fim) return;

        lz[getE(pos)] = num;
        lz[getD(pos)] = num;
    }

    void update(int pos, int ini, int fim, int p, int q, node val)
    {
        refresh(pos,ini,fim);
        if(p > fim || q < ini) return;

        if(p <= ini && fim <= q)
        {
            lz[pos] = val;
            refresh(pos,ini,fim);
            return;
        }

        int m = (ini + fim)/2;
        int e = getE(pos), d = getD(pos);

        update(e,ini,m,p,q,val);
        update(d,m+1,fim,p,q,val);

        seg[pos] = seg[e] + seg[d];
    }

    node query(int pos, int ini, int fim, int p, int q)
    {
        refresh(pos,ini,fim);
        // cerr << pos << " " << ini << " " << fim << "||\n";
        if(p > fim || q < ini) return nulo;

        if(p <= ini && fim <= q) return seg[pos];

        int m = (ini + fim)/2;
        int e = getE(pos), d = getD(pos);

        return compare(query(e,ini,m,p,q),query(d,m+1,fim,p,q));
    }
};

vector<pair<int,int>> segmentos[MAXN];

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    nulo = node(0);

    int N,M; cin >> N >> M;
    SEG seg; seg.create(); seg.create();

    set<int> aux;
    map<int,int> muda;

    for(int i = 1; i <= M; i++)
    {
        int id,l,r; cin >> id >> l >> r;
        aux.insert(l); aux.insert(r);
        segmentos[id].push_back({l,r});
    }

    int id = 1;
    while(!aux.empty())
    {
        int cur = *aux.begin();
        aux.erase(aux.begin());
        muda[cur] = id;
        id++;
    }

    for(int i = 1; i <= N; i++)
    {
        for(int j = 0; j < segmentos[i].size(); j++)
        {
            pair<int,int> cur = segmentos[i][j];
            segmentos[i][j].first = muda[cur.first];
            segmentos[i][j].second = muda[cur.second];
        }
    }

    int final = 0;

    for(int i = 1; i <= N; i++)
    {
        pair<int,int> resp;

        for(auto [l,r] : segmentos[i])
        {
            // l = muda[l]; r = muda[r];
            int idCur = seg.query(1,1,INF,l,r).id;
            // cerr << i << "||\n";
            pair<int,int> cur = dp[idCur];
            if(cur.first > resp.first)
            {
                resp.first = cur.first;
                resp.second = idCur;
            }
        }
        resp.first++;
        dp[i] = resp;
        for(auto [l,r] : segmentos[i])
        {
            seg.update(1,1,INF,l,r,node(i));
        }

        if(dp[i].first > dp[final].first)
            final = i;

    }


    int cur = final;
    cout << N - dp[final].first << "\n";
    while(cur != 0)
    {
        dp[cur].first = -1;
        cur = dp[cur].second;
    }

    for(int i = 1; i <= N; i++)
    {
        if(dp[i].first != -1) cout << i << " ";
    }

}
