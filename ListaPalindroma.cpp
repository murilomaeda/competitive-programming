#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e6 + 10;
int v[MAXN];
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    for(int i = 1; i <= n; i++) cin >> v[i];

    int op = 0;
    int l = 1, r = n;
    int curL = v[l], curR = v[r];
    while(r - l > 1)
    {
        // cerr << curL << " " << curR << "||\n";
        if(curL == curR)
        {
            l++; r--;

            curL = v[l];
            curR = v[r];
        }
        else if(curL < curR)
        {
            l++;

            curL += v[l]; op++;
        }
        else if(curR < curL)
        {
            r--;

            curR += v[r]; op++;
        }

    }

    // cerr << curL << " " << curR << "||\n";
    if(curL != curR) op++;
    cout << op;
}
