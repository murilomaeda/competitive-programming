#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,a,b; cin >> n >> a >> b;


    mutliset<int> health;
    for(int i = 0; i < n; i++)
    {
        int aux; cin >> aux;
        health.insert(aux);
    }

    int nb = 0;

    while(!health.empty())
    {
        int maior = *(--health.end());
        int segundo = *(----health.end());
    }
}
