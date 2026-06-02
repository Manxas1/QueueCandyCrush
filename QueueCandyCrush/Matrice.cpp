#include "Matrice.h"
#include "Affichage.h"
void initialisationMatrice(etMatrice *maMatrice)
{
	int compteur = 0;

	for (int longueur = 0; longueur < LONGUEUR; longueur++)
	{
		for (int largeur = 0; largeur < LARGEUR; largeur++)
		{

			//---------------------------------------------------------
			//On utilise rand pour rendre les case/gelatine aléatoires
			//---------------------------------------------------------
			maMatrice->tMatrice[longueur][largeur].enCouleur = (etCouleurCase) (rand() % 5);
			maMatrice->tMatrice[longueur][largeur].gelatine = false;
		}
	}

	return;
}
void initialisationGelatine(etMatrice* maMatrice, int dNbreGelatine)
{
	int compteur = 0;

	while (compteur < dNbreGelatine)
	{
		int i = rand() % LONGUEUR;
		int j = rand() % LARGEUR;

		// Si pas encore de gélatine ici
		if (!(maMatrice)->tMatrice[i][j].gelatine)
		{
			maMatrice->tMatrice[i][j].gelatine = true;
			compteur++;
		}
	}
}

//-----------------------------------
//				Swap
//-----------------------------------
bool swap(etMatrice* matrice, int ligne1, int colonne1, int ligne2, int colonne2)
{
	/*
	printf("SWAP: (%d,%d) <-> (%d,%d)\n", ligne1+1, colonne1+1, ligne2+1, colonne2+1);
	
	(void)_getch();
	*/

	//--------------------------------------------------
	//			On verifie si les cases sont adjaçentes
	//--------------------------------------------------
	if ( (abs(ligne1 - ligne2) == 1 && colonne1 == colonne2) ||
		(abs(colonne1 - colonne2) == 1 && ligne1 == ligne2) )
	{
			{
				etCouleurCase temp = matrice->tMatrice[ligne1][colonne1].enCouleur;

				matrice->tMatrice[ligne1][colonne1].enCouleur = matrice->tMatrice[ligne2][colonne2].enCouleur;
				matrice->tMatrice[ligne2][colonne2].enCouleur = temp;
				return true;
			}
	}

	else
		return false ;
}

int Verification(etMatrice* Matrice, Action* action)
{
	int ligne = action->premierPion[0];
	int colonne = action->premierPion[1];
	int match = 0;
	int pion = 0;

	//=================================================================================
	//			On verifie les match4 en premier a partir du premier pion
	//=================================================================================

	for (pion = 0; (pion < 2) && match == 0; pion++)
	{
		if (pion == 1)
		{
			ligne = action->autrePion[0];
			colonne = action->autrePion[1];
		}

		for (int l = 0; (l < LONGUEUR - 3) && match == 0; l++)
		{
			if (Matrice->tMatrice[l][colonne].enCouleur != VIDE &&

				Matrice->tMatrice[l][colonne].enCouleur ==
				Matrice->tMatrice[l + 1][colonne].enCouleur &&

				Matrice->tMatrice[l][colonne].enCouleur ==
				Matrice->tMatrice[l + 2][colonne].enCouleur &&
				Matrice->tMatrice[l][colonne].enCouleur ==
				Matrice->tMatrice[l + 3][colonne].enCouleur)
			{
				match = V4;
			}

		}



		for (int c = 0; (c < LARGEUR - 3) && match == 0; c++)
		{
			if (Matrice->tMatrice[ligne][c].enCouleur != VIDE &&


				Matrice->tMatrice[ligne][c].enCouleur ==
				Matrice->tMatrice[ligne][c + 1].enCouleur &&

				Matrice->tMatrice[ligne][c].enCouleur ==
				Matrice->tMatrice[ligne][c + 2].enCouleur &&
				Matrice->tMatrice[ligne][c].enCouleur ==
				Matrice->tMatrice[ligne][c + 3].enCouleur)

			{
				match = H4;
			}
		}

		//======================================================================================
		//			Ici on verifie les match 3 si aucun match 4 trouvé séquentielement
		//======================================================================================

		for (int c = 0; (c < LARGEUR - 2) && match == 0; c++)
		{
			if (Matrice->tMatrice[ligne][c].enCouleur != VIDE &&


				Matrice->tMatrice[ligne][c].enCouleur ==
				Matrice->tMatrice[ligne][c + 1].enCouleur &&

				Matrice->tMatrice[ligne][c].enCouleur ==
				Matrice->tMatrice[ligne][c + 2].enCouleur)
			{
				match = H3;
			}
		}


		for (int l = 0; (l < LONGUEUR - 2) && match == 0; l++)
		{
			if (Matrice->tMatrice[l][colonne].enCouleur != VIDE &&


				Matrice->tMatrice[l][colonne].enCouleur ==
				Matrice->tMatrice[l + 1][colonne].enCouleur &&

				Matrice->tMatrice[l][colonne].enCouleur ==
				Matrice->tMatrice[l + 2][colonne].enCouleur)
			{
				match = V3;
			}
		}



	}

	if (match != 0)
		return match;
	else
		return ERROR;


}


//------------------------------
//       pour plus tard
//------------------------------

bool victoire(etMatrice* matrice)
{
	bool win = true;
	for (int i = 0; i < LONGUEUR; i++)
	{
		for (int j = 0; j < LARGEUR; j++)
		{
			if (matrice->tMatrice[i][j].gelatine == true)
				win = false;
		}
	}
	return win;
}

bool Calcul(etMatrice* m, etQueue* queue)
{
	bool found = false ;

	
		

		//-------------------
		//   reset marquage
		//-------------------
		for (int i = 0; i < LONGUEUR; i++)
			for (int j = 0; j < LARGEUR; j++)
				m->tMatrice[i][j].deletematch = false;
		//-----------------
		//	  détection
		//-----------------
		SuppressionV3(m);
		SuppressionH3(m);
		SuppressionV4(m);
		SuppressionH4(m);

		//-------------
		//   check
		//-------------
		for (int i = 0; i < LONGUEUR; i++)
		{
			for (int j = 0; j < LARGEUR; j++)
			{
				if (m->tMatrice[i][j].deletematch)
					found = true;
			}
		}
		//-----------------
		//   résolution
		//-----------------
		if (found)
		{
			afficherMatrice(m, LONGUEUR / 2, LARGEUR / 2, queue);
			
			printf("Combo!\n");
			(void)_getch();
		}

		return found;

}



void Suppression(etMatrice* Matrice)
{
	//----------------------------------------
	//				Suppression
	//----------------------------------------

	for (int ligne = 0; ligne < LONGUEUR; ligne++)
	{
		for (int col = 0; col < LARGEUR; col++)
		{
			if (Matrice->tMatrice[ligne][col].deletematch)
			{
				Matrice->tMatrice[ligne][col].enCouleur = VIDE;
				Matrice->tMatrice[ligne][col].gelatine = false;
				Matrice->tMatrice[ligne][col].deletematch = false;
			}
		}
	}
}

void Gravite(etMatrice* Matrice)
{
	//------------------------------------------
	//				Gravité
	//------------------------------------------

	for (int colonne = 0; colonne < LARGEUR; colonne++)
	{
		int compteur = LONGUEUR - 1;

		for (int ligne = LONGUEUR - 1; ligne >= 0; ligne--)
		{
			if (Matrice->tMatrice[ligne][colonne].enCouleur != VIDE)
			{
				Matrice->tMatrice[compteur][colonne].enCouleur = Matrice->tMatrice[ligne][colonne].enCouleur;
				if (ligne != compteur)
				{
					Matrice->tMatrice[ligne][colonne].enCouleur = VIDE;
					Matrice->tMatrice[ligne][colonne].deletematch = false;
				}
				compteur--;
			}
		}

		//------------------------------------
		//			Remplissage
		//------------------------------------
		for (int ligne = compteur; ligne >= 0; ligne--)
		{
			if (Matrice->tMatrice[ligne][colonne].enCouleur == VIDE)
			{
				Matrice->tMatrice[ligne][colonne].enCouleur =
					(etCouleurCase)(rand() % NbrCouleur);

				Matrice->tMatrice[ligne][colonne].deletematch = false;

			}
		}
	}
}

void SuppressionV3(etMatrice* Matrice)
{
	//----------------------------------------
	//				Détection
	//----------------------------------------
	for (int ligne = 0; ligne < LONGUEUR - 2; ligne++)
	{
		for (int colonne = 0; colonne < LARGEUR; colonne++)
		{
			if (
				Matrice->tMatrice[ligne][colonne].enCouleur != VIDE &&


				Matrice->tMatrice[ligne][colonne].enCouleur ==
				Matrice->tMatrice[ligne + 1][colonne].enCouleur &&

				Matrice->tMatrice[ligne][colonne].enCouleur ==
				Matrice->tMatrice[ligne + 2][colonne].enCouleur
				)

			{
				Matrice->tMatrice[ligne][colonne].deletematch = true;
				Matrice->tMatrice[ligne + 1][colonne].deletematch = true;
				Matrice->tMatrice[ligne + 2][colonne].deletematch = true;
			}
		}
	}

}

void SuppressionH3(etMatrice* Matrice)
{
	//----------------------------------------
	//				Détection
	//----------------------------------------
	for (int ligne = 0; ligne < LONGUEUR; ligne++)
	{
		for (int colonne = 0; colonne < LARGEUR - 2; colonne++)
		{
			if (
				Matrice->tMatrice[ligne][colonne].enCouleur != VIDE &&


				Matrice->tMatrice[ligne][colonne].enCouleur ==
				Matrice->tMatrice[ligne][colonne + 1].enCouleur &&

				Matrice->tMatrice[ligne][colonne].enCouleur ==
				Matrice->tMatrice[ligne][colonne + 2].enCouleur
				)

			{
				Matrice->tMatrice[ligne][colonne].deletematch = true;
				Matrice->tMatrice[ligne][colonne + 1].deletematch = true;
				Matrice->tMatrice[ligne][colonne + 2].deletematch = true;
			}
		}
	}

}

void SuppressionH4(etMatrice* Matrice)
{
	//----------------------------------------------------------------------------------------------
	//					Meme procédé que match3, mais on marque toute la ligne
	//----------------------------------------------------------------------------------------------
	bool ligneDel = false;
	int SupprLigne;
	for (int ligne = 0; ligne < LONGUEUR; ligne++)
	{
		for (int colonne = 0; colonne < LARGEUR - 3; colonne++)
		{
			if (
				Matrice->tMatrice[ligne][colonne].enCouleur != VIDE &&


				Matrice->tMatrice[ligne][colonne].enCouleur ==
				Matrice->tMatrice[ligne][colonne + 1].enCouleur &&

				Matrice->tMatrice[ligne][colonne].enCouleur ==
				Matrice->tMatrice[ligne][colonne + 2].enCouleur &&
				Matrice->tMatrice[ligne][colonne].enCouleur ==
				Matrice->tMatrice[ligne][colonne + 3].enCouleur
				)

			{
				ligneDel = true;
				SupprLigne = ligne;
			}
		}
	}
	//-----------------------------------------------
	//					marquage
	//-----------------------------------------------
	if (ligneDel)
	{
		for (int colonne = 0; colonne < LARGEUR; colonne++)
		{

			Matrice->tMatrice[SupprLigne][colonne].deletematch = true;
		}
	}
}
void SuppressionV4(etMatrice* Matrice)
{
	//----------------------------------------------------------------------------------------------
	//					Meme procédé que match3, mais on marque toute la colonne
	//----------------------------------------------------------------------------------------------
	bool ColDel = false;
	int SupprCol;
	for (int ligne = 0; ligne < LONGUEUR - 3; ligne++)
	{
		for (int colonne = 0; colonne < LARGEUR; colonne++)
		{
			if (
				Matrice->tMatrice[ligne][colonne].enCouleur != VIDE &&


				Matrice->tMatrice[ligne][colonne].enCouleur ==
				Matrice->tMatrice[ligne + 1][colonne].enCouleur &&

				Matrice->tMatrice[ligne][colonne].enCouleur ==
				Matrice->tMatrice[ligne + 2][colonne].enCouleur &&
				Matrice->tMatrice[ligne][colonne].enCouleur ==
				Matrice->tMatrice[ligne + 3][colonne].enCouleur
				)

			{
				ColDel = true;
				SupprCol = colonne;
			}
		}
	}
	//-----------------------------------------------
	//					marquage
	//-----------------------------------------------
	if (ColDel)
	{
		for (int ligne = 0; ligne < LONGUEUR; ligne++)
		{
			Matrice->tMatrice[ligne][SupprCol].deletematch = true;
		}
	}
}

/*
void supressionv3(etMatrice* matrice, Action* action)
{
	//-------------------------------------
	//				Suppression
	//-------------------------------------
	
	for (int i = action->premierPion[0]; i <= action->autrePion[0]; i++)
	{
		matrice->tMatrice[i][action->premierPion[1]].enCouleur = VIDE;
		matrice->tMatrice[i][action->premierPion[1]].gelatine = false;
	}
	//---------------------------------
	//				Gravité
	//---------------------------------
	for (int passage = 0; passage < action->autrePion[0]; passage++)
	{
		for (int i = LONGUEUR - 1; i > 0; i--)
		{
			if (matrice->tMatrice[i][action->premierPion[1]].enCouleur == VIDE)
			{
				matrice->tMatrice[i][action->premierPion[1]].enCouleur = matrice->tMatrice[i - 1][action->premierPion[1]].enCouleur;
				matrice->tMatrice[i - 1][action->premierPion[1]].enCouleur = VIDE;
			}
		}
	}
	//------------------------------
	//			remplissage
	//------------------------------
	for (int i = LONGUEUR - 1; i >= 0; i--)
	{
		if (matrice->tMatrice[i][action->premierPion[1]].enCouleur == VIDE)
		{
			matrice->tMatrice[i][action->premierPion[1]].enCouleur = (etCouleurCase)(rand() % 5);
		}
	} 

}

void suppressionh3(etMatrice* matrice, Action* action)
{
	// int ligne = (int)(action->premierPion);


	//-------------------------------------
	//				Suppression
	//-------------------------------------

	for (int colonne = action->premierPion[1]; colonne <= action->autrePion[1]; colonne++)
	{
		matrice->tMatrice[action->premierPion[0]][colonne].enCouleur = VIDE;
		matrice->tMatrice[action->premierPion[0]][colonne].gelatine = false;
	}
	//---------------------------------
	//				Gravité
	//---------------------------------
	for (int colonne = action->premierPion[1]; colonne <= action->autrePion[1]; colonne++)
	{
		for (int ligne = action->autrePion[0]; ligne >= action->premierPion[0]; ligne--)
		{
			matrice->tMatrice[ligne][colonne].enCouleur =
				matrice->tMatrice[ligne - 1][colonne].enCouleur;
		}

		matrice->tMatrice[0][colonne].enCouleur = VIDE;
	}
	//-----------------------------------
	//			remplissage
	//-----------------------------------
	for (int colonne = action->premierPion[1]; colonne <= action->autrePion[1]; colonne++)
	{
		if (matrice->tMatrice[0][colonne].enCouleur == VIDE)
		{
			matrice->tMatrice[0][colonne].enCouleur = (etCouleurCase)(rand() % 5);
		}
	}

}

void suppressionh4(etMatrice* matrice, Action* action)
{
	//-------------------------------------
	//				Suppression
	//-------------------------------------
	for (int colonne = LARGEUR - 1; colonne >= 0; colonne--)
	{
		matrice->tMatrice[action->premierPion[0]][colonne].enCouleur = VIDE;
		matrice->tMatrice[action->premierPion[0]][colonne].gelatine = false;
	}
	//---------------------------------
	//				Gravité
	//---------------------------------
	for (int colonne = 0; colonne < LARGEUR ; colonne++)
	{
		for (int ligne = LONGUEUR - 1; ligne > 0; ligne--)
		{
			matrice->tMatrice[ligne][colonne].enCouleur =
			matrice->tMatrice[ligne - 1][colonne].enCouleur;
		}

		matrice->tMatrice[0][colonne].enCouleur = VIDE;
	}
	//-----------------------------------
	//			remplissage
	//-----------------------------------
	for (int colonne = 0; colonne < LARGEUR; colonne++)
	{
		if (matrice->tMatrice[0][colonne].enCouleur == VIDE)
		{
			matrice->tMatrice[0][colonne].enCouleur = (etCouleurCase)(rand() % 5);
		}
	}

}
void suppressionv4(etMatrice* matrice, Action* action)
{
	//-------------------------------------
	//				Suppression
	//-------------------------------------
	for (int ligne = LONGUEUR - 1; ligne >= 0; ligne--)
	{
		matrice->tMatrice[ligne][action->premierPion[1]].enCouleur = VIDE;
		matrice->tMatrice[ligne][action->premierPion[1]].gelatine = false;
	}
	//------------------------------
	//			remplissage
	//------------------------------
	for (int ligne = 0; ligne < LONGUEUR; ligne++)
	{
		if (matrice->tMatrice[ligne][action->premierPion[1]].enCouleur == VIDE)
		{
			matrice->tMatrice[ligne][action->premierPion[1]].enCouleur = (etCouleurCase)(rand() % 5);
		}
	}

}

void Calcul(etMatrice* m, etQueue* q, int *dRC)
{
	Action a;

	// =====================================================
	//					HORIZONTAL 4
	// =====================================================
	for (int i = 0; i < LONGUEUR; i++)
	{
		for (int j = 0; j < LARGEUR - 3; j++)
		{
			if (m->tMatrice[i][j].enCouleur != VIDE &&
				m->tMatrice[i][j].enCouleur == m->tMatrice[i][j + 1].enCouleur &&
				m->tMatrice[i][j].enCouleur == m->tMatrice[i][j + 2].enCouleur &&
				m->tMatrice[i][j].enCouleur == m->tMatrice[i][j + 3].enCouleur)
			{
				strcpy_s(a.nomAction, "suppressionh4");

				a.premierPion[0] = i;
				a.premierPion[1] = j;

				a.autrePion[0] = i;
				a.autrePion[1] = j + 3;

				addQueue(q, &a, *dRc);
			}
		}
	}

	// =====================================================
	//					VERTICAL 4
	// =====================================================
	for (int i = 0; i < LONGUEUR - 3; i++)
	{
		for (int j = 0; j < LARGEUR; j++)
		{
			if (m->tMatrice[i][j].enCouleur != VIDE &&
				m->tMatrice[i][j].enCouleur == m->tMatrice[i + 1][j].enCouleur &&
				m->tMatrice[i][j].enCouleur == m->tMatrice[i + 2][j].enCouleur &&
				m->tMatrice[i][j].enCouleur == m->tMatrice[i + 3][j].enCouleur)
			{
				strcpy_s(a.nomAction, "suppressionv4");

				a.premierPion[0] = i;
				a.premierPion[1] = j;

				a.autrePion[0] = i + 3;
				a.autrePion[1] = j;

				addQueue(q, &a, *dRc);
			}
		}
	}

	// =====================================================
	//					 HORIZONTAL 3
	// =====================================================
	for (int i = 0; i < LONGUEUR; i++)
	{
		for (int j = 0; j < LARGEUR - 2; j++)
		{
			if (m->tMatrice[i][j].enCouleur != VIDE &&
				m->tMatrice[i][j].enCouleur == m->tMatrice[i][j + 1].enCouleur &&
				m->tMatrice[i][j].enCouleur == m->tMatrice[i][j + 2].enCouleur)
			{
				strcpy_s(a.nomAction, "suppressionh3");

				a.premierPion[0] = i;
				a.premierPion[1] = j;

				a.autrePion[0] = i;
				a.autrePion[1] = j + 2;

				addQueue(q, &a, *dRc);
			}
		}
	}

	// =====================================================
	//					 VERTICAL 3
	// =====================================================
	for (int i = 0; i < LONGUEUR - 2; i++)
	{
		for (int j = 0; j < LARGEUR; j++)
		{
			if (m->tMatrice[i][j].enCouleur != VIDE &&
				m->tMatrice[i][j].enCouleur == m->tMatrice[i + 1][j].enCouleur &&
				m->tMatrice[i][j].enCouleur == m->tMatrice[i + 2][j].enCouleur)
			{
				strcpy_s(a.nomAction, "suppressionv3");

				a.premierPion[0] = i;
				a.premierPion[1] = j;

				a.autrePion[0] = i + 2;
				a.autrePion[1] = j;

				addQueue(q, &a, *dRc);
			}
		}
	}
}
*/


	

