#include <iostream>
#include <windows.h>
#include "Action.h"
#include "Queue.h"
#include "Affichage.h"
#include "Matrice.h"


int main()
{
    SetConsoleOutputCP(CP_UTF8);
    srand(time(NULL));

    int nbrGelatine = 30;
    int dRC;

    Action actionRetiree;

    Action actionLue;

    etQueue stQueueAction;

    etMatrice maMatrice;
    

    initAction(&actionLue);

    initQueue(&stQueueAction);

    initialisationMatrice(&maMatrice, nbrGelatine);

    afficherMatrice(&maMatrice);
    //=================================================
    //         Lecture d'actions suivi de l'add
    //=================================================
    for (int i = 0; i < NBRACTION; i++)
    {
        printf("Veuillez d'abord nommer votre action.\n");

        fgets(actionLue.nomAction, NOMACTION, stdin);

        printf("Veuillez ensuite donner la coordonée x du premier pion\n");
        while (scanf_s("%d", &actionLue.premierPion[0]) != 1)
        {
            printf("un chiffre s'il vous plait\n");
            while (getchar() != '\n');
        }
        printf("La coordonée Y\n");
        while (scanf_s("%d", &actionLue.premierPion[1]) != 1)
        {
            printf("un chiffre s'il vous plait\n");
            while (getchar() != '\n');
        }
        printf("Veuillez ensuite donner la coordonée x de l'autre pion\n");
        while (scanf_s("%d", &actionLue.autrePion[0]) != 1)
        {
            printf("un chiffre s'il vous plait\n");
            while (getchar() != '\n');
        }
        printf("Veuillez ensuite donner la coordonée y de l'autre pion\n");
        while (scanf_s("%d", &actionLue.autrePion[1]) != 1)
        {
            printf("un chiffre s'il vous plait\n");
            while (getchar() != '\n');
        }

        while (getchar() != '\n');

        //----------------------------------
        //      Appel d'add a la fin
        //----------------------------------

        addQueue(&stQueueAction, actionLue, &dRC);

        if (dRC != OK)
            {
                printf("Il n'y a plus de place dans la file\n");
                (void)getchar();
                i = NBRACTION;
            }
    }

    //-------------------------------
    //          test d'un get
    //-------------------------------
    getQueue(&stQueueAction, &actionRetiree, &dRC);

    if (dRC != OK)
    {
        printf("la queue est vide\n");
        (void)getchar();
    }


    //--------------------------------
    //          Affichage
    //--------------------------------
    printf("Voici le tableau\n\n");

    for (int i = 0; i < stQueueAction.count; i++)
    {
        printf("%s \n", stQueueAction.tabAction[stQueueAction.top].nomAction);
        printf("%d : %d \n", stQueueAction.tabAction[stQueueAction.top].premierPion[0], stQueueAction.tabAction[stQueueAction.top].premierPion[1]);
        printf("%d : %d \n", stQueueAction.tabAction[stQueueAction.top].autrePion[0], stQueueAction.tabAction[stQueueAction.top].autrePion[1]);

        stQueueAction.top = (stQueueAction.top + 1) % stQueueAction.size;
    }

    printf("Derniere action retiree :\n%s", actionRetiree.nomAction);
    (void)getchar();

}

