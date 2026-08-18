#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 3e5 + 10;

vector<pair<int,int>> v(MAXN);
int freq[MAXN*2];

int resp = 0;
void dc(int ini, int fim)
{
    if(ini == fim)
        return;

    int m = (ini + fim)/2;

    vector<int> mnp(fim - m + 1);
    vector<int> mxp(fim - m + 1);

    int l = m, idmx = m, idmn = m;

    while(l >= ini)
    {

    }

}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;


}
