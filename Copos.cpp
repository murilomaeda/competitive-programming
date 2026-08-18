#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f
using namespace std;

int calc(int a, int b, int n)
{
    if(n%(a*b) != 0) return INF;

    int c = n/(a*b);
    // cerr << a << " " << b << " " << c << "||\n";
    return 2*(a*b + b*c + a*c);
}
int32_t main()
{
    int n; cin >> n;
    int aux = (int)sqrt(n) + 1;

    int resp = INF;
    for(int i = 1; i <= aux; i++)
    {
        for(int j = i; j <= aux; j++)
        {
            resp = min(resp,calc(i,j,n));
        }
    }
    cout << resp;
}
