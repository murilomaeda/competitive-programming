#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e5 + 10;

int sum[MAXN], maior[MAXN], pai[MAXN], custo[MAXN];
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;

    int pGeral = 0;
    for(int i = 1; i <= n; i++)
    {
        cin >> pai[i] >> custo[i];

        if(pai[i] == i)
        {
            pGeral = i;
        }
        else
        {
            sum[pai[i]] += custo[i];
            maior[pai[i]] = max(maior[pai[i]], custo[i]);
        }

    }

    int resp = 0;

    for(int i = 1; i <= n; i++)
    {
        resp += sum[i] - maior[i];
    }

    resp += custo[pGeral];

    if(n == 1) resp = 0;
    cout << resp;

}
