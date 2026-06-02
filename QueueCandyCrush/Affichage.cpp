#pragma once
#include "Affichage.h"

//-------------------------------------------------------------------------------------
//              Reset (important pour revenir à la couleur normale)
//-------------------------------------------------------------------------------------
#define RESET   "\x1b[0m"

//-----------------------------------------------------
//                Couleurs de texte
//-----------------------------------------------------
#define BRILLANT "\x1b[47m"
#define RED     "\x1b[38;5;196m"
#define GREEN   "\x1b[38;5;46m"
#define YELLOW  "\x1b[38;5;226m"
#define BLUE    "\x1b[38;5;27m"
#define PURPLE "\x1b[38;5;93m"  // mauve 
#define BG_GRAY    "\x1b[48;5;240m"
#define BG_RED "\x1b[41m"




void afficherMatrice(etMatrice* maMatrice, int cx, int cy, etQueue* Queue)
{
	printf("\x1b[H");

	for (int i = 0; i < LONGUEUR + 15; i++)
	{
		printf("\x1b[2K\n");
	}

	printf("\x1b[H");;
	
	const char* COULEUR_ANSI[5] = {
	YELLOW,
	GREEN,
	BLUE,
	RED,
	PURPLE
	};
	const char* BONBONS[5] = {
	"🍍", // Jaune
	"🍏", // Vert
	"🍒", // Bleu
	"🍉", // Rouge
	"🍇", // Mauve
	};

	//--------------------------------------------
	//      Boucle d'affichage adaptative(haut)
	//--------------------------------------------
	printf("\t\t\t    ");

	for (int i = 0; i < LARGEUR; i++)
	{
		if (i < 9)
			printf("%2d   ", i + 1);
		else
			printf("%d  ", i + 1);
	}
	printf("\n\t\t\t  -");


	for (int bordSuperieur = 0; bordSuperieur < LARGEUR; bordSuperieur++)
		printf("-----");

	printf("\n");

	//--------------------------------------------------------------------------
	//       Boucle pour les barres | suivi de l'affichage des caractères
	//--------------------------------------------------------------------------
	for (int ligne = 0; ligne < LONGUEUR; ligne++)
	{

		printf("\t\t\t%c | ", ligne + 'A');


		for (int colonne = 0; colonne < LARGEUR; colonne++)
		{
			if (ligne == cx && colonne == cy)
			{
				printf("►%s%s%s%s | ",
					BG_GRAY,
					COULEUR_ANSI[maMatrice->tMatrice[ligne][colonne].enCouleur],
					BONBONS[maMatrice->tMatrice[ligne][colonne].enCouleur],RESET
				);
			}
			else
			{
				if (maMatrice->tMatrice[ligne][colonne].deletematch == true) 
					printf("%s%s%s%s | ",
						BG_RED, COULEUR_ANSI[maMatrice->tMatrice[ligne][colonne].enCouleur],
						BONBONS[maMatrice->tMatrice[ligne][colonne].enCouleur],
						RESET);
				else if (maMatrice->tMatrice[ligne][colonne].gelatine == true)
					printf("%s%s%s%s | ", BRILLANT, COULEUR_ANSI[maMatrice->tMatrice[ligne][colonne].enCouleur], BONBONS[maMatrice->tMatrice[ligne][colonne].enCouleur], RESET);
				else
				{
					printf("%s%s%s | ", COULEUR_ANSI[maMatrice->tMatrice[ligne][colonne].enCouleur], BONBONS[maMatrice->tMatrice[ligne][colonne].enCouleur], RESET);
				}
			}
		}

		//--------------------------------------------
		//       Boucle d'affichage adaptative(bas)
		//--------------------------------------------
		printf("\n\t\t\t  -");

		for (int bordSuperieur = 0; bordSuperieur < LARGEUR; bordSuperieur++)
			printf("-----");

		printf("\n");

		

	}
}

	void LirePionAChanger(Action * action, etMatrice * maMatrice, etQueue * Queue)
	{
		int x = LARGEUR/2, y = LONGUEUR/2;
		char c = 0;
		printf("Selection du premier pion\n");
		(void)_getch();

		while (c != '\r')
		{
			afficherMatrice(maMatrice, x, y, Queue);
			c = _getch();


			switch (c)
			{
			case KEY_UP:    x--; break;
			case KEY_DOWN:  x++; break;
			case KEY_LEFT:  y--; break;
			case KEY_RIGHT: y++; break;
			}

			if (x < 0) x = 0;
			if (x >= LONGUEUR) x = LONGUEUR - 1;
			if (y < 0) y = 0;
			if (y >= LARGEUR) y = LARGEUR - 1;
		}

		action->premierPion[0] = x;
		action->premierPion[1] = y;



		
	
		c = 0;

		printf("Selection du second pion \n");
		(void)_getch();

		while (c != '\r')
		{
			afficherMatrice(maMatrice,x, y, Queue);
			c = _getch();

			switch (c)
			{
			case KEY_UP:    x--; break;
			case KEY_DOWN:  x++; break;
			case KEY_LEFT:  y--; break;
			case KEY_RIGHT: y++; break;
			}

			if (x < 0) x = 0;
			if (x >= LONGUEUR) x = LONGUEUR - 1;
			if (y < 0) y = 0;
			if (y >= LARGEUR) y = LARGEUR - 1;
		}

		action->autrePion[0] = x;
		action->autrePion[1] = y;
	}