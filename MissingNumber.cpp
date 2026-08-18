#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;
int marc[MAXN];
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;

    int aux;
    while(cin >> aux) marc[aux] = 1;

    for(int i = 1; i <= n; i++) if(!marc[i])
        cout << i;
}
