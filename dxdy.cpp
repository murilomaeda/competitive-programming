#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int i,j;

	int di[8] = {-1,-1,-1,0,0,1,1,1};
	int dj[8] = {-1,0,1,-1,1,-1,0,1};

	for(int k = 0; i < 8; i++)
	{
		int nI = i + di[k];
		int nJ = j + dj[k]; 

		if(nI >= 0 and nI < N and nJ >= 0 and nJ < M and matrix[i][j] == matrix[nI][nJ])
		{
			
		}
	}
}