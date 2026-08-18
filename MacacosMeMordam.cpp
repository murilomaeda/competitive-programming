#include<bits/stdc++.h>
#define int long long
using namespace std;

struct Ponto
{
    int x,y;

    Ponto(int a = 0, int b = 0) : x(a), y(b) {}

    Ponto operator-(Ponto outro)
    {
        Ponto resp;
        resp.x = x - outro.x;
        resp.y = y - outro.y;
        return resp;
    }

    bool operator<(Ponto outro)
    {
        return x < outro.x;
    }
};

int cross(Ponto a, Ponto b)
{
    return (a.x*b.y - a.y*b.x);
}

vector<Ponto> p;
vector<Ponto> uhull;

void makeUHull()
{
    int topo = -1;

    for(int i = 0; i < p.size(); i++)
    {
        while(topo > 0 && cross(uhull[topo] - uhull[topo - 1], p[i] - uhull[topo]) >=  0)
        {
            uhull.pop_back();
            topo--;
        }

        uhull.push_back(p[i]);
        topo++;
    }
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;

    for(int i = 0; i < n; i++)
    {
        int a,b; cin >> a >> b;

        p.emplace_back(a,b);
    }

    sort(p.begin(),p.end());

    makeUHull();

    cout << uhull.size() - 1;
}
