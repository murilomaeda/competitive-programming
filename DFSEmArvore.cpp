#include<bits/stdc++.h>
using namespace std;

void dfs(int v, int pai)
{
	for(int viz : grafo[v])
	{
		if(viz == pai) continue;

		dfs(viz,v);
	}
}



int main()
{

}