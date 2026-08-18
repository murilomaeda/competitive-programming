#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int v[3]; cin >> v[0] >> v[1] >> v[2];
    int l,h; cin >> l >> h;

    bool dah = false;
    for(int i = 0; i < 3; i++)
    {
        for(int j = i + 1; j < 3; j++)
            if(min(v[i],v[j]) <= min(l,h) && max(v[i],v[j]) <= max(l,h)) dah = true;
    }

    if(dah) cout << "S";
    else cout << "N";
}
