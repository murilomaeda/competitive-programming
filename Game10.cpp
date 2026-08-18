#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,d,a; cin >> n >> d >> a;

    if(d >= a) cout << d - a;
    else cout << ((n - a + 1) + (d - 1));
}
