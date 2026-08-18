#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int a,b; cin >> b >> a;

    pair<int,int> resp = {-3,-3};
    for(int i = 1; i <= a; i++)
    {
        int aux;
        if(a % i == 0)
        {
            aux = a/i;
            if(b == 2*(aux + i + 2))
            {
                resp.first = min(i,aux);
                resp.second = max(i,aux);
                break;
            }
        }
    }

    cout << resp.first + 2 << " " << resp.second + 2;
}
