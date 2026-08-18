#include<bits/stdc++.h>
using namespace std;
bool marc[3];
int prox[3];
int main()
{
    int n; cin >> n;
    int a[3]; cin >> a[0] >> a[1] >> a[2];

    prox[0] = a[0];
    prox[a[0]] = a[a[0]];
    prox[a[1]] = a[a[1]];
    prox[a[2]] = a[a[2]];

    int cur = 0;
    int tam = 0;
    vector<int> cic;
    while(!marc[cur])
    {
        marc[cur] = true;
        cic.push_back(cur);
        cur = prox[cur];
        tam++;
    }
    if(a[0] != 0 && a[1] != 0 && a[2] != 0)
    {
        n--;
        tam--;
        int balonga = n%tam;
        int ult = cic[1 + balonga];
        cout << tam + 1 << "\n" << ult;
        return 0;
    }
    int balonga = n%tam;
    int ult = cic[0 + balonga];
    cout << tam << "\n" << ult;
}
