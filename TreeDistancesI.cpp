#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;

int resp[MAXN], mxprof[MAXN];
multiset<int> prof[MAXN];
vector<int> grafo[MAXN];

void precalc(int v, int p)
{
    prof[v].insert(0);
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        precalc(viz,v);

        mxprof[v] = max(mxprof[v], mxprof[viz] + 1);
        prof[v].insert(mxprof[viz] + 1);
    }
}

void calc(int v, int p)
{
    // cerr << "aq ";
    resp[v] = *(--prof[v].end());
    // cerr << v << "||\n";
    for(int viz : grafo[v])
    {
        if(viz == p) continue;


        prof[v].erase(prof[v].find(mxprof[viz] + 1));

        int newmx = *(--prof[v].end()) + 1;
        // cerr << viz << "||\n";

        prof[viz].insert(newmx);

        calc(viz,v);

        prof[v].insert(mxprof[viz] + 1);
        prof[viz].erase(prof[viz].find(newmx));
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;

    for(int i = 1; i < n; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    precalc(1,1);

    calc(1,1);

    for(int i = 1; i <= n; i++)
        cout << resp[i] << " ";
}
