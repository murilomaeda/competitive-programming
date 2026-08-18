#include<bits/stdc++.h>
using namespace std;
int main()
{
    int a,b; cin >> a >> b;

    int cnt = 0;

    int lim = sqrt(b);
    // cerr << lim;
    map<int,bool> marc;
    for(int i = 0; i <= lim; i++)
    {
        int quad = i*i;
        int cub = i*i*i;
        marc[cub] = true;

        if(marc[quad] && quad >= a && quad <= b) cnt++;
    }

    // for(int i = a; i <= b; i++) if(marc[i] > 1) cnt++;
    cout << cnt;
}
