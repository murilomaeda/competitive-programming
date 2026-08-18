#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    int sum = 0;
    vector<int> v;

    for(int i = 0; i < n; i++) {int x; cin >> x; v.push_back(x); sum += x;}
    for(int i = 0; i < n; i++) {v.push_back(v[i]);}

    if(sum%2) {cout << "N"; return 0;}

    sum /= 2;

    int l = 0, r = 0;
    int scur = v[0];
    bool achou = false; int ini = -1, fim = -1;
    bool dah = false;
    while(r < 2*n && l < n)
    {
        // cerr << l << " " << r << " " << scur << "||\n";
        if(scur == sum)
        {
            if(achou && (r+1)%n != ini) {dah = true; break;}
            else {achou = true; ini = l; fim = r+1;}
        }

        if(scur >= sum) {scur -= v[l]; l++;}
        else {r++; scur += v[r];}
    }

    if(dah) cout << "S";
    else cout << "N";
}
