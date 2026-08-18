#include<bits/stdc++.h>
using namespace std;
int main()
{
    int d,g; cin >> d >> g;


    int resp = 0;
    int a = d, b = g;

    while(a > 0)
    {
        resp = max(resp, min(a/6,b));
        a--;
        b += 4;
    }

    a = d, b = g;

    while(b > 0)
    {
        resp = max(resp,min(a/6,b));
        b -= 4;
        a += 1;
    }

    cout << resp;
}
