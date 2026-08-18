#include<bits/stdc++.h>
using namespace std;

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    bool ehPrimo = true;
    for(int i = 2; i < sqrt(N) + 1; i++)
    {
        if(N%i == 0) ehPrimo = false;
    }

    if(ehPrimo && N != 1)
        cout << N << " é primo\n";
    else
        cout << N << " não é primo\n";
}




