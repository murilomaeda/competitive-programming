#include<bits/stdc++.h>
#define int long long
using namespace std;

unordered_map<int,int> isPerfect;
void precalc()
{
    for(int i = 1; i <= 1000000; i++) isPerfect[i*i] = i;
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    precalc();

    for(int i = 1; i <= 1000; i++)
    {
        cerr << "here\n";
        if(isPerfect[i*i + i*i] != 0)
        {
            cout << i*i << " " << isPerfect[i*i + i*i] << "||\n";
        }
    }
}   