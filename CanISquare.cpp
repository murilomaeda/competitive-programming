#include<bits/stdc++.h>
// #define int long long
using namespace std;

// map<int,int> marc;

void solve()
{
    int N; cin >> N;

    long double sum = 0.0;
    for(int i = 1; i <= N; i++)
    {
        long double aux; cin >> aux;
        sum += aux;
    }
    cerr << sqrt(sum)*sqrt(sum) << "||\n";

    double unga = (int) sqrt(sum);

    if(sum - (unga*unga) <= 0.00000001)
        cout << "yes\n";
    else
        cout << "no\n";

}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;
    while(T--)
        solve();
}
