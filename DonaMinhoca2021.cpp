#include<bits/stdc++.h>
using namespace std;
const int MAXN = 5e4 + 10;

pair<int,int> dia;
int comp, resp;
bool removed[MAXN];
int freq[MAXN], sub[MAXN];
vector<int> grafo[MAXN];
void achaDia(int v, int p, int dist)
{
    if((dist > dia.second))
    {
        dia.first = v;
        dia.second = dist;
    }

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        achaDia(viz,v,dist + 1);
    }
}

void achaSub(int v, int p)
{
    sub[v] = 1;
    for(int viz : grafo[v])
    {
        if(viz == p || removed[viz]) continue;

        achaSub(viz,v);

        sub[v] += sub[viz];
    }
}

int FindCentroid(int v, int p, int size)
{
    for(int viz : grafo[v])
    {
        if(viz == p || removed[viz]) continue;

        if(sub[viz] > size/2) return FindCentroid(viz,v,size);
    }
    return v;
}

void calc(int v, int p, int prof)
{
    // cerr << comp - prof - 1 << " " << prof << "||\n";
    resp += freq[comp - prof];
    // cerr << resp << "||\n";

    for(int viz : grafo[v])
    {
        if(viz == p || removed[viz]) continue;

        calc(viz,v,prof + 1);
    }
}

void achaProf(int v, int p, int prof)
{
    freq[prof + 1]++;
    for(int viz : grafo[v])
    {
        if(viz == p || removed[viz]) continue;

        achaProf(viz,v,prof+1);
    }
}

void Decompose(int node)
{
    achaSub(node,node);
    int Centroid = FindCentroid(node,node,sub[node]);

    // cerr << Centroid << "||\n";

    for(int viz : grafo[Centroid])
    {
        if(removed[viz]) continue;

        calc(viz,Centroid,1);
        achaProf(viz,Centroid,1);
    }

    for(int i = 0; i <= comp; i++) { freq[i] = 0;}

    removed[Centroid] = true;

    for(int viz : grafo[Centroid])
    {
        if(!removed[viz]) Decompose(viz);
    }


}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 0; i < n - 1; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dia = {0,0};
    achaDia(1,1,1);

    dia = {dia.first,0};
    achaDia(dia.first,dia.first,1);

    comp = dia.second;

    Decompose(1);

    cout << comp << "\n";
    cout << resp;
}
