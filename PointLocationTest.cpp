#include<bits/stdc++.h>
#define int long long
using namespace std;

struct Ponto
{
    int x, y;

    Ponto(int x = 0, int y = 0) : x(x), y(y) {}

    Ponto operator+(Ponto outro)
    {
        Ponto resp;
        resp.x = x + outro.x;
        resp.y = y + outro.y;
        return resp;
    }

    Ponto operator-(Ponto outro)
    {
        Ponto resp;
        resp.x = x - outro.x;
        resp.y = y - outro.y;
        return resp;
    }
};

int cross(Ponto a, Ponto b)
{
    return a.x*b.y - a.y*b.x;
}

void solve()
{
    Ponto p1,p2,p3;
    cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y;

    Ponto dif1 = p2 - p1, dif2 = p3 - p1;

    int aux = cross(dif1,dif2);

    // cerr << aux << "||\n";

    if(aux == 0) cout << "TOUCH\n";
    else if(aux > 0) cout << "LEFT\n";
    else if(aux < 0) cout << "RIGHT\n";
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
