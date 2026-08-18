#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 2e5 + 10;

int T = 555;
int v[MAXN], block[MAXN], resp[MAXN];
map<int,int> comp;
int freq[MAXN];

struct query
{
    int l,r,id;

    query(int a = INF, int b = INF, int c = INF) : l(a), r(b), id(c) {}

    bool operator<(query outro)
    {
        // if(outro.id == INF) return true;
        if(l/T == outro.l/T) return r < outro.r;

        return l/T < outro.l/T;
    }
};



int dist = 1;
void add(int id)
{
    if(id == 0) return;
    if(freq[v[id]] == 0) dist++;
    // cerr << id << "+\n";
    freq[v[id]]++;

}

void erase(int id)
{
    if(id == 0) return;
    // cerr << id << "-\n";
    freq[v[id]]--;
    if(freq[v[id]] == 0) {dist--;}
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n, m; cin >> n >> m;
    vector<query> queries(m);

    int cnt = 1;
    for(int i = 1; i <= n; i++)
    {
        cin >> v[i];

        if(comp[v[i]] == 0) comp[v[i]] = cnt++;
        v[i] = comp[v[i]];
    }

    for(int i = 0; i < m; i++)
    {
        int a,b; cin >> a >> b;
        // query aux(a,b,i);
        queries[i] = query(a,b,i);
    }

    sort(queries.begin(), queries.end());
    int q = queries[0].l, p = queries[0].l; freq[v[q]]++;
    for(int i = 0; i < m; i++)
    {
        query cur = queries[i];

        // cerr << cur.l << " " << cur.r << "||\n";
        while(p < cur.l) {erase(p); p++;}
        while(p > cur.l) {p--; add(p);}

        while(q < cur.r) {q++; add(q);}
        while(q > cur.r ) {erase(q); q--;}

        resp[cur.id] = dist;

        // cerr << "\n";
    }

    for(int i = 0; i < m; i++)
    {
        cout << resp[i] << "\n";
    }

}
