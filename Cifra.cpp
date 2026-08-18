#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    string s,t; cin >> s >> t;

    int dif = (s[0] - t[0])%26;
    if(dif < 0) dif = 26 + dif;
    bool dah = true;
    for(int i = 0; i < s.size(); i++)
    {
        int curdif = (s[i] - t[i])%26;
        if(curdif < 0) curdif = 26 + curdif;

        // cerr << curdif << "||\n";

        if(curdif != dif) dah = false;
    }

    if(dah) cout << "S";
    else cout << "N";
}
