#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;
int v[MAXN];

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n, k; cin >> n >> k;

    for(int i = 0; i < n; i++)
        cin >> v[i];

    sort(v, v + n);

    int ini = 0, fim = n - 1;
    int resp = 0;
    while(ini <= fim)
    {

        if(ini != fim && v[fim] + v[ini] <= k)
        {
            resp++;
            fim--;
            ini++;
        }
        else
        {
            fim--;
            resp++;
        }
    }

    cout << resp;
}
