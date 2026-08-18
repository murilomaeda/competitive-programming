#include<bits/stdc++.h>
using namespace std;

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    int resp = 0;
    for(int i = 1; i <= sqrt(N) + 1; i++)
    {
        if(N%i == 0) resp++;
    }

    cout << resp << "\n";
}