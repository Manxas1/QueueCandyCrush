#pragma once
#include "action.h"
#define TAILLEMAX 100
#define NBRACTION 4
#define OK 0
#define ERROR -1
typedef struct etQueue {
	Action tabAction[TAILLEMAX];
	int top;
	int next;
	int size;
	int count;
} etQueue;

void initAction(Action* actionLue);
void initQueue(etQueue* stQueueAction);
int addQueue(etQueue* stQueueAction, Action *actionLue, int *returnCode);
int getQueue(etQueue* stQueueAction, Action *result, int *returnCode);