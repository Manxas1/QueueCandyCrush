#include "Queue.h"
#include "action.h"
#include <iostream>

//===========================================================
//						Initialisation
//===========================================================
void initAction(Action *actionLue)
{
	actionLue->nomAction[0] = {0};
	actionLue->premierPion[0] = {0};
	actionLue->autrePion[0] = {0};
}

void initQueue (etQueue *stQueueAction)
{
	stQueueAction->tabAction[NBRACTION] = { 0 };
	stQueueAction->next = 0;
	stQueueAction->top = 0;
	stQueueAction->size = NBRACTION;
	stQueueAction->count = 0;
}


//==========================================================================================
//                                      AddQueue
//==========================================================================================
int addQueue(etQueue *stQueueAction, Action actionLue)
{
	//---------------------------------------------------------------
	//					Verification de place
	//---------------------------------------------------------------
	if (stQueueAction->count == stQueueAction->size)
		return -1;
	

	//-----------------------------------------------------
	//				Copie d'action dans stQueue
	//-----------------------------------------------------

	stQueueAction->tabAction[stQueueAction->next] = actionLue;


	//---------------------------------------------
	//				Avancement d'index
	//---------------------------------------------
	stQueueAction->next = (stQueueAction->next + 1) % stQueueAction->size;

	stQueueAction->count++;

	return 1;



}


//=============================================================================================
//      Fonction getQueue, si il retourne -1 alors il n'a pas pu retourner d'action.
//=============================================================================================
int getQueue(etQueue* stQueueAction, Action *result)
{	

	if (stQueueAction->count == 0)
		return -1;

	//-------------------------------------------------------------------------------------
	//          On retourne via pointeur l'action retirée par la fonction
	//-------------------------------------------------------------------------------------
	*result = stQueueAction->tabAction[stQueueAction->top];


	//--------------------------------------------------------------------
	//			  J'avance l'index top(de façon circulaire)
	//--------------------------------------------------------------------
	stQueueAction->top = (stQueueAction->top + 1) % stQueueAction->size;

	stQueueAction->count--;

	return 1;
	

}
