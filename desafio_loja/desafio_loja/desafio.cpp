#include <stdio.h>
#include <string.h>

/*
	Desenvolvido por Lorenna Vitória de Souza e Silva

	Consegui desenvolver o código e aplicar a lógica proposta no desafio sem muitas dificuldades.
	No entanto, tive um pouco de dificuldade na parte de manipulação de strings e precisei pesquisar
	mais a fundo sobre o uso de funções como getchar(), fgets(), strcspn(), entender o conceito de
	limpar o buffer do teclado, remover o caractere '\n' das entradas, etc.
	Ainda tenho um pouco de dificuldade nessa parte, mas consegui aplicar os conceitos para finalizar o desafio.
*/


void exibirMenu() {
	printf("\n----------MENU----------\n");
	printf("1 - Cadastrar novo produto e preco\n");
	printf("2 - Listar precos\n");
	printf("3 - Buscar produto pelo nome\n");
	printf("4 - Mostrar preco mais caro e mais barato\n");
	printf("5 - Media de precos\n");
	printf("6 - Cadastrar nome da loja\n");
	printf("7 - Sair\n");
	printf("\n------------------------\n");
	printf("\nEscolha uma opcao: ");

}

void cadastrarNomeLoja(char nomeLoja[], int tamanho) {
	printf("Digite o nome da loja: ");
	getchar(); 
	fgets(nomeLoja, tamanho, stdin);  
	nomeLoja[strcspn(nomeLoja, "\n")] = '\0';  
	printf("Nome da loja cadastrada: %s\n", nomeLoja);
}

void cadastrarProduto(char produtos[10][50], float precos[10], int *qtd){

	if (*qtd >= 10) {
		printf("Limite de produtos atingido!\n");
		return;
	}

	printf("Digite o nome do produto: ");
	getchar();
	fgets(produtos[*qtd], 50, stdin); 
	produtos[*qtd][strcspn(produtos[*qtd], "\n")] = '\0'; 

	printf("Digite o preco do produto: R$ ");
	scanf_s("%f", &precos[*qtd]); 

	(*qtd)++;
	printf("Produto cadastrado com sucesso!\n");

}

void listarPrecos(char produtos[10][50], float precos[10],int *qtd) {

	if (*qtd == 0) {
		printf("Nenhum produto cadastrado!\n");
		return;
	}

	printf("\n----------TABELA DE PRECOS----------\n");
	printf("\n");
	for (int i = 0; i < *qtd; i++) {
		printf("%d) %s ---> R$ %.2f\n", i + 1, produtos[i], precos[i]);

	}
	printf("\n------------------------------------\n");
}

void mediaPrecos(float precos[10], int *qtd){

	if (*qtd == 0) {
		printf("Nenhum produto cadastrado!\n");
		return;
	}

	double media = 0;
	for (int i = 0; i < *qtd; i++) {
		media += precos[i];
	}

	media = media / *qtd;
	printf("Media dos precos R$ %.2f\n", media);
}

void maiorMenorPreco(char produtos[10][50], float precos[10], int *qtd) {
	if (*qtd == 0) {
		printf("Nenhum produto cadastrado!\n");
		return;
	}

	int indiceMaior = 0;
	int indiceMenor = 0;

	for (int i = 1; i < *qtd; i++) {
		if (precos[i] > precos[indiceMaior]) {
			indiceMaior = i;
		}
		if (precos[i] < precos[indiceMenor]) {
			indiceMenor = i;
		}
	}

	printf("\nProduto mais caro: %s ---> R$ %.2f\n", produtos[indiceMaior], precos[indiceMaior]);
	printf("Produto mais barato: %s ---> R$ %.2f\n", produtos[indiceMenor], precos[indiceMenor]);
}

void buscarProdutoPorNome(char produtos[10][50], float precos[10], int *qtd) {
	if (*qtd == 0) {
		printf("Nenhum produto cadastrado!\n");
		return;
	}

	char nomeBusca[50];
	printf("Digite o nome do produto que deseja buscar: ");
	getchar(); 
	fgets(nomeBusca, 50, stdin);
	nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

	int encontrado = 0;

	for (int i = 0; i < *qtd; i++) {
		if (strcmp(produtos[i], nomeBusca) == 0) { 
			printf("Produto encontrado: %s ---> R$ %.2f\n", produtos[i], precos[i]);
			encontrado = 1;
			break; 
		}
	}

	if (!encontrado) {
		printf("Produto nao encontrado!\n");
	}
}

int main() {

	int opcao;
	char nomeLoja[100] = "";
	char produtos[10][50];
	float precos[10];
	int qtdProdutos = 0;


	do {

		exibirMenu();
		scanf_s("%d", &opcao);

		switch (opcao) {
			case 1:
				cadastrarProduto(produtos, precos, &qtdProdutos);
				break;
			case 2:
				listarPrecos(produtos, precos, &qtdProdutos);
				break;
			case 3:
				buscarProdutoPorNome(produtos, precos, &qtdProdutos);
				break;
			case 4:
				maiorMenorPreco(produtos, precos, &qtdProdutos);
				break;
			case 5:
				mediaPrecos(precos, &qtdProdutos);
				break;
			case 6:
				cadastrarNomeLoja(nomeLoja, sizeof(nomeLoja));
				break;
			case 7:
				printf("Saindo...\n");
				printf("A loja ** %s ** agradece\n", nomeLoja);
				break;
			default:
				printf("Opcao invalida!\n");

		}

	} while (opcao != 7);


	return 0;

}