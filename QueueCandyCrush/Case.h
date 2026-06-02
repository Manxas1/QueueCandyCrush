#pragma once


typedef enum etCouleurCase
{
	VIDE = -1,
	Jaune,
	Vert,
	Bleu,
	Rouge,
	Mauve,
	NbrCouleur
}etCouleurCase;

typedef struct etCase
{
	etCouleurCase enCouleur = VIDE;
	bool gelatine = false;
	bool deletematch = false;
}etCase;