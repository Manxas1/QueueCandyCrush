#pragma once
#define NOMACTION 20
typedef struct Action
{
	char nomAction[NOMACTION];
	int premierPion[2];
	int autrePion[2];
} Action;