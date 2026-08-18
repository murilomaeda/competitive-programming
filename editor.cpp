#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 1e6 + 10;
// const int MAXL = 5e3 + 10;

int l[MAXN];

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    int iniL,iniC,fimL,fimC; cin >> iniL >> iniC >> fimL >> fimC;
    iniC--;
    fimC--;

    for(int i = 1; i <= N; i++)
        cin >> l[i];

    if(iniC == fimC)
        cout << fimL - iniL


}
