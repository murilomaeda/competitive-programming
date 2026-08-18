#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int a,b; cin >> a >> b;

    vector<int> rA, rB;
    while(a != 0 && b != 0)
    {
        if(a%10 > b%10) rA.push_back(a%10);
        else if(a%10 == b%10)
        {
            rA.push_back(a%10);
            rB.push_back(b%10);
        }
        else
            rB.push_back(b%10);

        a -= a%10; a /= 10;
        b -= b%10; b/= 10;
    }

    while(a > 0)
    {
        rA.push_back(a%10);
        a -= a%10; a /= 10;
    }

    while(b > 0)
    {
        rB.push_back(b%10);
        b -= b%10; b/= 10;
    }

    int pow = 1;
    int respA = 0;
    for(int i = 0; i < rA.size(); i++)
    {
        respA += rA[i]*pow;
        pow *= 10;
    }

    pow = 1;
    int respB = 0;
    for(int i = 0; i < rB.size(); i++)
    {
        respB += rB[i]*pow;
        pow *= 10;
    }

    if(!rA.size()) respA = -1;
    if(!rB.size()) respB = -1;

    cout << min(respA,respB) << " " << max(respA,respB);
}
