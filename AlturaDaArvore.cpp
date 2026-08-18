#include<bits/stdc++.h>
using namespace std;

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int x; cin >> x;

    if(x == 1) cout << "1\n";
    if(x == 2) cout << "2\n";
    if(x == 3) cout << "4\n";
    if(x == 4) cout << "5\n";
    if(x == 5) cout << "7\n";
    if(x > 5) cout << (x - 5)*6 + 7 << "\n";
}
