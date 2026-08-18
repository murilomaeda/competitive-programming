#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;

int v[MAXN];
map<int,bool> marc;

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 0; i < n; i++)
        cin >> v[i];

    int ini = 0, fim = 1;
    marc[v[0]] = true;
    int resp = 1;
    while(ini < fim && fim < n)
    {
        while(marc[v[fim]])
        {
            marc[v[ini]] = false;
            ini++;
        }

        marc[v[fim]] = true;

        resp = max(resp, fim - ini + 1);

        fim++;
    }

    cout << resp;
}
