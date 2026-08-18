#include<bits/stdc++.h>
using namespace std;

int main()
{
	int N = 10;

	int pares[20], impares[20];

	int qtdPares = 0, qtdImpares = 0;
	for(int i = 1; i <= N; i++)
	{
		int number;
		scanf("%d",&number);

		if(x%2 == 0)
		{
			pares[qtdPares] = number;
			qtdPares++;
		}
		else 
		{
			impares[qtdImpares] = number;
			qtdImpares++;
		}
	}

	for(int i = 0; i < qtdPares; i++)
	{
		printf("%d ",pares[i]);
	}

	printf("\n");

	for(int i = 0; i < qtdImpares; i++)
	{
		printf("%d ",impares[i]);
	}
}