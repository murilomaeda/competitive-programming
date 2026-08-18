#include<bits/stdc++.h>
using namespace std;

const int MAXN = 310;
double dp[MAXN][MAXN][MAXN];
int N;

double calc(int i, int j, int k)
{
    if(dp[i][j][k] != -1) return dp[i][j][k];

    int S = i + j + k;
    double expected = N;

    if(i > 0) expected += i * calc(i-1, j, k);
    if(j > 0) expected += j * calc(i+1, j-1, k);
    if(k > 0) expected += k * calc(i, j+1, k-1);

    return dp[i][j][k] = expected/S;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> N;
    int c1 = 0, c2 = 0, c3 = 0;
    for(int i = 0; i < N; i++)
    {
        int a;
        cin >> a;
        if(a == 1) c1++;
        else if(a == 2) c2++;
        else if(a == 3) c3++;
    }

    for(int i = 0; i <= N; i++)
    {
    	for(int j = 0; j <= N; j++)
    	{
    		for(int k = 0; k <= N; k++)
    			dp[i][j][k] = -1;
    	}
    }
    dp[0][0][0] = 0;

    cout << fixed << setprecision(10) << calc(c1, c2, c3) << "\n";
    return 0;
}