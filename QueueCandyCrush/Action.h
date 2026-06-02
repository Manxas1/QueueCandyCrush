#pragma once
#define NOMACTION 30

typedef struct Action
{
	char nomAction[NOMACTION];
	int premierPion[2];
	int autrePion[2];
} Action;