#include<bits/stdc++.h>
using namespace std;
int main()
{
    cout << "1\n";
    int N = 200000;

    cout << N << "\n";
    int cnt = 0;
    for(int i = 1; i <= N; i++)
    {
        cout << 1000000 - cnt << " ";
        cnt++;
    }

    cout << "\n";
}