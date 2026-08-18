#include<bits/stdc++.h>
using namespace std;

int main()
{
	double Nota[5];

	for(int i = 0; i < 5; i++)
	{
		scanf("%lf",&Nota[i]);
	}

	int Menor;

	for(int i = 0; i < 5; i++)
	{
		if(Nota[i] <= Nota[0] && Nota[i] <= Nota[1] && Nota[i] <= Nota[2] && Nota[i] <= Nota[3] && Nota[i] <= Nota[4])
			Menor = i;
	}

	int Maior;
	for(int i = 0; i < 5; i++)
	{
		if(Nota[i] >= Nota[0] && Nota[i] >= Nota[1] && Nota[i] >= Nota[2] && Nota[i] >= Nota[3] && Nota[i] >= Nota[4])
			Maior = i;
	}
	double Resposta = Nota[0] + Nota[1] + Nota[2] + Nota[3] + Nota[4] - Nota[Maior] - Nota[Menor];

	printf("%.1lf",Resposta);
}