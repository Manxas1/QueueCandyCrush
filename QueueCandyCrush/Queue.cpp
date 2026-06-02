#include "Queue.h"
#include "action.h"
#include <iostream>

//===========================================================
//						Initialisation
//===========================================================
void initAction(Action *Action)
{
	Action->nomAction[0] = { 0 };
	Action->premierPion[0] = {0};
	Action->autrePion[0] = {0};
}

void initQueue (etQueue *stQueueAction)
{
	stQueueAction->tabAction[NBRACTION];
	stQueueAction->next = 0;
	stQueueAction->top = 0;
	stQueueAction->size = NBRACTION;
	stQueueAction->count = 0;
}


//==========================================================================================
//                                      AddQueue
//==========================================================================================
int addQueue(etQueue *stQueueAction, Action *actionLue, int *returnCode)
{
	//---------------------------------------------------------------
	//					Verification de place
	//---------------------------------------------------------------
	if (stQueueAction->count == stQueueAction->size)
		return ERROR;
	

	//-----------------------------------------------------
	//				Copie d'action dans stQueue
	//-----------------------------------------------------

	stQueueAction->tabAction[stQueueAction->next] = *actionLue;


	//---------------------------------------------
	//				Avancement d'index
	//---------------------------------------------
	stQueueAction->next = (stQueueAction->next + 1) % stQueueAction->size;

	stQueueAction->count++;

	return OK;



}


//=============================================================================================
//      Fonction getQueue, si il retourne -1 alors il n'a pas pu retourner d'action.
//=============================================================================================
int getQueue(etQueue* stQueueAction, Action *result, int *returnCode)
{	

	if (stQueueAction->count == 0)
		return ERROR;

	//-------------------------------------------------------------------------------------
	//          On retourne via pointeur l'action retirée par la fonction
	//-------------------------------------------------------------------------------------
	*result = stQueueAction->tabAction[stQueueAction->top];


	//--------------------------------------------------------------------
	//			  J'avance l'index top(de façon circulaire)
	//--------------------------------------------------------------------
	stQueueAction->top = (stQueueAction->top + 1) % stQueueAction->size;

	stQueueAction->count--;

	return OK;
	

}
