#pragma once
#define ERROR -1
#define V4 1
#define H4 2
#define V3 3
#define H3 4
#define LONGUEUR 10
#define LARGEUR 10
#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77
#include "Case.h"
#include "Action.h"
#include "Queue.h"
#include <iostream>
typedef struct etMatrice
{
	etCase tMatrice[LONGUEUR][LARGEUR];

}etMatrice;

void initialisationMatrice(etMatrice *maMatrice);
bool swap(etMatrice* matrice, int ligne1, int colonne1, int ligne2, int colonne2);
/*
void supressionv3(etMatrice* matrice, Action* action);
void suppressionh3(etMatrice* matrice, Action* action);
void suppressionh4(etMatrice* matrice, Action* action);
void suppressionv4(etMatrice* matrice, Action* action);
void Calcul(etMatrice* pMatrice, etQueue* pQueue);
*/
int Verification(etMatrice* matrice, Action* action);
void SuppressionV3(etMatrice *matrice);
void Suppression(etMatrice* Matrice);
void Gravite(etMatrice* Matrice);
void SuppressionH3(etMatrice* Matrice);
void SuppressionV4(etMatrice* Matrice);
void SuppressionH4(etMatrice* Matrice);
bool Calcul(etMatrice* Matrice, etQueue *Queue);
bool victoire(etMatrice* matrice);
void initialisationGelatine(etMatrice* maMatrice, int dNbreGelatine);