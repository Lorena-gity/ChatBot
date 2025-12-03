#pragma once

struct Text {
	char* Caracteres;
	int TamVet;
	int CapMaxVet;
};

void Create(Text* endereco, int tam);
void Init(Text* endereco, const char* str);
void Destroy(Text* endereco);
void Show(Text* endereco);
void Print(Text* endereco);
void Read(Text* endereco);
char CharAt(Text* endereco, int posicao);
void Grow(Text* endereco, int novoTam);
void Add(Text* destino, Text* fonte);
void Highlight(Text* endereco);
void Boxed(Text* endereco);