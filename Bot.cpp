#include <iostream>
using namespace std;

#define CorRosa "\033[38;5;206m" // definindo cores
#define Reset "\033[0m"

const char* respostas[] = {
	"> Oi! Como vai você?",
	"> O que você faz?",
	"> É difícil programar?",
	"> Você conhece Lorena?",
	"> Ela me criou, sabe?",
	"> Sou um chatbot..",
	"> Tenho que ir! Tchau!"
};

void Answer(int posicao) {
	const int totalRespostas = sizeof(respostas) / sizeof(respostas[0]); // quantidade total de respostas
	int indice = posicao % totalRespostas; // garantindo que o índice nunca ultrapasse o tamanho do vetor
	cout << CorRosa << respostas[indice] << Reset << endl; // exibindo a resposta correspondente
}