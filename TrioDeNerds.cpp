#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    string a,b,c; cin >> a >> b >> c;
    map<string,int> m;
    m[a] ++;
    m[b] ++;
    m[c] ++;
    if(m[a] > 1 || m[b] > 1 || m[c] > 1) cout << "N";
    else cout << "S";
}
