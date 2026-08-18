#include<bits/stdc++.h>
#define int long long
using namespace std;
int primes[50];

int n,k;

int resp = 0;
void calc(int prod, int id, int num)
{

    // prod *= primes[id];
    if(prod > n || prod == 0) return;

    if(id >= k)
    {
        if(prod == 1) return;
        // cerr << prod << "\n";
        if(num%2 == 1) resp += (n/prod);
        else resp -= (n/prod);
        return;
    }

    id++;
    if(id < k) calc(prod * primes[id], id, num + 1);

    calc(prod, id, num);


}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n >> k;

    for(int i = 0; i < k; i++)
        cin >> primes[i];
    primes[k] = 1;

    calc(primes[0],0,1);
    calc(1,0,0);

    cout << n - resp;
}
