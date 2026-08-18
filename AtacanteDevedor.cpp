#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;
int a[MAXN], b[MAXN];
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 0; i < n; i++) {cin >> a[i];}
    for(int i = 0; i < n; i++) {cin >> b[i];}

    int rec = 0, dev = 0;
    for(int i = 0; i < n; i++)
    {
        int dif  =  a[i] - b[i];
        if(dif < 0) rec += abs(dif);
        else dev += abs(dif);
    }
    cout << dev << " " << rec;
}
