#include<bits/stdc++.h>
using namespace std;
struct ponto
{
    double x, y;

    ponto(double a = 0, double b = 0) : x(a), y(b) {}

    ponto operator+ (ponto outro)
    {
        ponto resp;
        resp.x = x + outro.x;
        resp.y = y + outro.y;
        return resp;
    }

    ponto operator- (ponto outro)
    {
        ponto resp;
        resp.x = x - outro.x;
        resp.y = y - outro.y;
        return resp;
    }

    ponto operator* (ponto outro)
    {
        ponto resp;
        resp.x = (x * outro.x) - (outro.y * outro.y);
        resp.y = (x * outro.y) + (y * outro.x);
        return resp;
    }

    ponto operator* (double outro)
    {
        ponto resp;
        resp.x = x * outro;
        resp.y = y * outro;
        return resp;
    }

    ponto operator/ (double outro)
    {
        ponto resp;
        resp.x = x / outro;
        resp.y = y / outro;
        return resp;
    }
};
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    double k; cin >> k;

    k *= acos(-1);
    k /= 180;


    ponto v; cin >> v.x >> v.y;

    ponto mult;
    mult.x = cos(k);
    mult.y = sin(k);

    ponto resp = v * mult;

    cout << setprecision(9);
    cout << resp.x << " " << resp.y;

}
