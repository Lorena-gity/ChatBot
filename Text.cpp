#include <iostream>
#include <cstring>
using namespace std;

struct Text {
	char* Caracteres;
	int TamVet;
	int CapMaxVet;
};

void Create(Text* endereco, int tam) {
	const char* CorCinza = "\033[90m";
	const char* Reset = "\033[0m";

	endereco->Caracteres = new char[tam]; // alocando vetor de caracteres
	endereco->TamVet = 0; // inicializando demais membros
	endereco->CapMaxVet = tam; // definindo capacidade máxima do vetor

#ifdef DEBUG
	cout << CorCinza << "> Texto com " << tam << " caracteres foi criado.\n" << Reset;
#endif
}

void Init(Text* endereco, const char* str) {
	int tam = 0;

	while (str[tam] != '\0') { // calculando o tamanho da string (sem '\0')
		tam++;
	}

	endereco->Caracteres = new char[tam]; // criando o vetor dinâmico de caracteres

	for (int i = 0; i < tam; i++) { // copiando os caracteres um a um (sem '\0')
		endereco->Caracteres[i] = str[i];
	}

	endereco->TamVet = tam; // ajustando registro
	endereco->CapMaxVet = tam;
}

void Destroy(Text* endereco) {
	const char* CorCinza = "\033[90m";
	const char* Reset = "\033[0m";

#ifdef DEBUG
	cout << CorCinza << "> Texto com " << endereco->CapMaxVet << " caracteres foi liberado.\n" << Reset;
#endif

	delete[] endereco->Caracteres; // liberando memória previamente alocada
}

void Show(Text* endereco) {
	for (int i = 0; i < endereco->TamVet; i++) {
		if (endereco->Caracteres[i] != '*' && endereco->Caracteres[i] != '\n') {
			cout << endereco->Caracteres[i]; // exibindo texto ignorando os caracteres especiais
		}
	}
}

void Print(Text* endereco) {
	const char* CorVermelho = "\033[38;5;88m";
	const char* Reset = "\033[0m";

	cout << CorVermelho; // mudando cor do texto para vermelho
	cout << "> Entendi: \"";
	Show(endereco);
	cout << "\"" << Reset << "\n"; // resetando cor
}

void Read(Text* endereco) {
	char c;
	int i = 0;

	cout << "> "; // apenas visual, não entra no texto

	while (i < endereco->CapMaxVet) { // enquanto não atingir a capacidade máxima do vetor, lê caractere
		cin.get(c);
		endereco->Caracteres[i] = c;
		i++;

		if (c == '\n') { // se (enter), encerre
			break;
		}
	}

	if (i == endereco->CapMaxVet && endereco->Caracteres[i - 1] != '\n') { // verificando se chegou ao limite máximo do vetor e se o último caractere não é uma quebra de linha
		endereco->Caracteres[i - 1] = '\n'; // garantindo que o último carcatere seja '\n', se terminou por que atingiu o limite
	}

	endereco->TamVet = i; // atualizando tamanho do texto (incluindo '\n')
}

char CharAt(Text* endereco, int posicao) {
	if (posicao >= 0 && posicao < endereco->TamVet) { // se posição é válida, retorna o caractere daquela posição.
		return endereco->Caracteres[posicao];
	}
	else {
		return '\0';
	}
}

void Grow(Text* endereco, int novoTam) {
	const char* CorCinza = "\033[90m";
	const char* Reset = "\033[0m";

	int capAntiga = endereco->CapMaxVet; // guardando capacidade máxima de vetor antiga
	char* novoVet = new char[novoTam]; // criando vetor dinamico com novo tamanho
	int limite;

	if (endereco->TamVet < novoTam) { // definindo limite de cópia, se o tamanho do vetor for menor que o novo tamanho
		limite = endereco->TamVet;  // usa o tamanho atual
	}
	else { // senão
		limite = novoTam; // usa novo tamanho
	}

	for (int i = 0; i < limite; i++) {
		novoVet[i] = endereco->Caracteres[i]; // copiando os caracteres do vetor antigo para o novo, até o limite definido
	}

	delete[] endereco->Caracteres; // liberando vetor antigo

	endereco->Caracteres = novoVet; // atualizando ponteiro para apontar para o novo vetor
	endereco->CapMaxVet = novoTam; // atualizando tamanho para nova capacidade máxima

	if (endereco->TamVet > novoTam) {
		endereco->TamVet = novoTam; // se o novo tamanho for menor, ajusta o tamanho atual pra não ultrapassar o limite
	}

#ifdef DEBUG
	cout << CorCinza << "> Expandindo texto de " << capAntiga << " para " << novoTam << " caracteres.\n" << Reset;
#endif
}

void Add(Text* destino, Text* fonte) {
	const char* CorCinza = "\033[90m";
	const char* Reset = "\033[0m";

	if (destino->CapMaxVet < destino->TamVet + fonte->TamVet) { // verificando se tem espaço suficiente no destino
		int novaCapacidade = destino->TamVet + fonte->TamVet;
		Grow(destino, novaCapacidade); // chamando Grow para expandir a capacidade de destino se nescessário
	}

#ifdef DEBUG
	cout << CorCinza << "> Adicionando \"";
	for (int i = 0; i < fonte->TamVet; i++) { // percorrendo todos os caracteres da fonte
		if (fonte->Caracteres[i] != '*' && fonte->Caracteres[i] != '\n') { // ignorando '*' e impedindo quebra de linha indesejada
			cout << fonte->Caracteres[i]; // mostrando cada caractere que será adicionado
		}
	}
	cout << "\"" << Reset << "\n";
#endif

	for (int i = 0; i < fonte->TamVet; i++) { // copiando conteúdo da fonte para o final do destino
		destino->Caracteres[destino->TamVet + i] = fonte->Caracteres[i]; // inserindo cada caractere da fonte no vetor do destino
	}

	destino->TamVet += fonte->TamVet; // atualizando tamanho total do texto destino
}

void Highlight(Text* endereco) {
	const char* CorRosa = "\033[38;5;206m";
	const char* FundoRosa = "\033[48;5;206;30m";
	const char* Reset = "\033[0m";

	bool destaque = false; // controlando se estamos dentro de um trecho destacado
	cout << CorRosa; // garante que o texto comece rosa, mesmo antes de encontrar '*'

	for (int i = 0; i < endereco->TamVet; i++) { // percorrendo cada caractere do texto
		char c = endereco->Caracteres[i]; // armazenando o caractere atual em 'c'

		if (c == '*') {
			destaque = !destaque; // alternando o estado do destaque a cada '*'

			if (destaque) {
				cout << FundoRosa; // ativando fundo rosa (ativando destaque)
			}
			else {
				cout << Reset << CorRosa; // voltando ao rosa normal (fim do destaque)
			}
			continue; // ignora a impressão do próprio '*'
		}

		if (c != '\n') {
			cout << c; // imprimindo o caractere normalmente
		}
		else {
			cout << endl; // pula linha se encontrar '\n'
		}
	}
	cout << Reset; // garantindo que as cores voltem ao padrão no final
}

void Boxed(Text* endereco) {
	const char* CorBranco = "\033[37m";
	const char* Reset = "\033[0m";

	int comprimento = 0;

	for (int i = 0; i < endereco->TamVet; i++) { // percorrendo todos os caracteres do texto armazenado no vetor
		if (endereco->Caracteres[i] != '*' && endereco->Caracteres[i] != '\n') { // ignorando asteriscos e quebras de linha ao contar o comprimento visível
			comprimento++; // calculando comprimento visível do texto
		}
	}

	// desenhando linha superior da caixa (branca)
	cout << CorBranco << "\xC9"; // canto superior esquerdo (┌)
	for (int i = 0; i < comprimento + 2; i++) { // +2 para espaços laterais
		cout << "\xCD"; // linha horizontal (─)
	}
	cout << "\xBB" << endl; // canto superior direito (┐)

	// linha do texto
	cout << CorBranco << "\xBA" << " "; // borda esquerda (│) em branco e espaço interno
	Highlight(endereco);
	cout << CorBranco << " " << "\xBA" << endl; // volta para branco e desenha a borda direita (│)

	// desenhando linha inferior da caixa (branca)
	cout << CorBranco << "\xC8"; // canto inferior esquerdo (└)
	for (int i = 0; i < comprimento + 2; i++) {
		cout << "\xCD"; // linha horizontal (─)
	}
	cout << "\xBC" << endl; // canto inferior direito (┘)

	cout << Reset; // resetando cor ao final
}