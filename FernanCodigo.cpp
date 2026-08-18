#include <cstdio>
int main(){
	float t,d;
	printf("Digite o valor total da compra\n");
	scanf("%f",&t);
	printf("Digite o valor percentual do desconto\n");
	scanf("%f",&d);
	printf("\n Voce pagara: %f reais",t-t*d/100);
	printf("\n \n E voce tera poupado: %f reais",t*d/100);
	return 0;
}
