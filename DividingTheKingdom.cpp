#include<bits/stdc++.h>
using namespace std;

const int MAXN = 5e5 + 10;

vector<pair<int,int>> grafo[MAXN];
vector<array<int,3>> edges;

struct dsu{
    vector<int> id, sz, bip, c;

    dsu(int n) : id(n), sz(n, 1), bip(n, 1), c(n){
        iota(id.begin(), id.end(), 0);
    }

    int find(int a){ return a == id[a] ? a : find(id[a]); }
    int color(int a){ return a == id[a] ? c[a] : c[a] ^ color(id[a]); }

    void unite(int a, int b){
        bool change = color(a) == color(b);
        a = find(a), b = find(b);
        if(a==b){
            if(change) bip[a] = 0;
            return;
        }

        if(sz[a] < sz[b]) swap(a, b);
        if(change) c[b] = 1;
        sz[a] += sz[b], id[b] = a, bip[a] &= bip[b];
    }
};


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,M; cin >> N >> M;

    for(int i = 1; i <= M; i++)
    {
        int a,b,c; cin >> a >> b >> c;

        grafo[a].push_back({b,c});
        grafo[b].push_back({a,c});
        array<int,3> aux = {c,a,b};
        edges.push_back(aux);
    }

    edges.push_back({0,0,0});
    sort(edges.begin(),edges.end());
    reverse(edges.begin(),edges.end());

    vector<pair<int,int>> aux; 
    int at = -1;
    dsu d(N + 1 );
    bool dah = true;
    vector<int> resp;
    int t1 = 0, t2 = 0, t3 = 0, t4 = 0;
    int comp1 = -1;
    set<pair<int,int>> comp2;
    for(array<int,3> cur : edges)
    {
        if(cur[0] != at)
        {


            for(pair<int,int> x : aux)
            {
                d.unite(x.first,x.second);
                if(!d.bip[d.find(x.first)] || !d.bip[d.find(x.second)]) dah = false;
            }

            if((t1 >= 1 && t2 >= 1) || (t3 >= 1 && t4 >= 1) || comp1 == -2 || comp2.size() > 1) resp.push_back(at);
            cerr << at << "||\n";

            // cerr << t1 << " " << t2 << " " << t3 << " " << t4 << " " << comp1 << "||\n"; 

            t1 = 0, t2 = 0, t3 = 0, t4 = 0;
            comp1 = -1;
            comp2.clear();
        }
        if(!dah) break;

        at = cur[0];

        if(d.find(cur[1]) > d.find(cur[2])) swap(cur[1],cur[2]);

        if(d.find(cur[1]) == d.find(cur[2]))
        {
            int c1 = d.color(cur[1]), c2 = d.color(cur[2]);
            if(c1 == c2)
            {
                if(c1 == 0) t1++;
                else t2++;
            }

            if(comp1 != d.find(cur[1]))
            {
                if(comp1 == -1) comp1 = d.find(cur[1]);
                else comp1 = -2;
            }
        }
        else
        {
            int c1 = d.color(cur[1]), c2 = d.color(cur[2]);
            comp2.insert({d.find(cur[1]),d.find(cur[2])});
            if(c1 == c2)
            {
                if(c1 == 0) t1++;
                else t2++;
            }
            else
            {
                if(c1 == 0) t3++;
                else t4++;
            }
        }
        aux.push_back({cur[1],cur[2]});
    }

    if(dah) resp.push_back(0);

    reverse(resp.begin(),resp.end());

    for(int x : resp) cout << x << "\n";
    if(resp.size() == 0)
    {
        cout << "IMPOSSIBLE\n";
    }
}