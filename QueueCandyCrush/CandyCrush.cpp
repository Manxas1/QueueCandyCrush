#include <iostream>
#include "Action.h"
#include "Queue.h"
#include "Affichage.h"
#include "Matrice.h"
int main()
{
    srand(time(NULL));
    system("chcp 65001 > nul");

    int niveau = 1;
    int dRC = 1;

    Action actionLue;
    Action actionRetiree;

    etQueue stQueueAction;
    etMatrice maMatrice;

    initAction(&actionLue);
    initAction(&actionRetiree);
    initQueue(&stQueueAction);
    int nbrGelatine = niveau * 10;
    int nbrCoupRestants = nbrGelatine * 3;
    initialisationMatrice(&maMatrice);

    // =========================================
    //          INITIALISATION NIVEAU
    // =========================================
    while (Calcul(&maMatrice, &stQueueAction))
    {
        Suppression(&maMatrice);
        Gravite(&maMatrice);
    }
    initialisationGelatine(&maMatrice, nbrGelatine);

    while (niveau <= 3 && nbrCoupRestants > 0)
    {
        // =========================================
        //          AJOUT ACTIONS DE BASE
        // =========================================
        strcpy_s(actionLue.nomAction, "AFFICHAGE");
        addQueue(&stQueueAction, &actionLue, &dRC);


        // =========================================
        //              TRAITEMENT QUEUE
        // =========================================
        while (getQueue(&stQueueAction, &actionRetiree, &dRC) == OK)
        {
            //------------------------------------------------
            //Ici pour débuguer ce qui se passe dans la queue
            //------------------------------------------------

            /*
            printf("\n \n%s \n", (stQueueAction.tabAction[0]));
            (void)_getch();
            */

            if (strcmp(actionRetiree.nomAction, "AFFICHAGE") == OK)
            {
                
                afficherMatrice(&maMatrice, LONGUEUR/2, LARGEUR/2,&stQueueAction);

                printf("\nNombre de coups restants : %d\n", nbrCoupRestants);
                (void)_getch();

                strcpy_s(actionLue.nomAction, "LECTURE");
                addQueue(&stQueueAction, &actionLue, &dRC);
            }

            if (strcmp(actionRetiree.nomAction, "LECTURE") == 0)
            {
                LirePionAChanger(&actionLue, &maMatrice, &stQueueAction);

                strcpy_s(actionLue.nomAction, "SWAP");
                addQueue(&stQueueAction, &actionLue, &dRC);
            }

            if (strcmp(actionRetiree.nomAction, "SWAP") == OK)
            {
                bool swapValide;
                
                    swapValide = swap(&maMatrice,
                                 actionRetiree.premierPion[0],
                                 actionRetiree.premierPion[1],
                                 actionRetiree.autrePion[0],
                                 actionRetiree.autrePion[1]);

                    nbrCoupRestants--;

                    if (!swapValide || Verification(&maMatrice, &actionRetiree) == ERROR)
                    {
                        printf("Swap invalide, ou pas de match, recommencez");
                        (void)getchar();

                        swap(&maMatrice,
                            actionRetiree.premierPion[0],
                            actionRetiree.premierPion[1],
                            actionRetiree.autrePion[0],
                            actionRetiree.autrePion[1]);
                        nbrCoupRestants++;
                    }               

                strcpy_s(actionLue.nomAction, "CALCUL");
                addQueue(&stQueueAction, &actionLue, &dRC);
            }

            if (strcmp(actionRetiree.nomAction, "CALCUL") == OK)
            {
                if(Calcul(&maMatrice, &stQueueAction))
                {
                    strcpy_s(actionLue.nomAction, "SUPPRESSION");
                    addQueue(&stQueueAction, &actionLue, &dRC);
                }
              
            }

            if (strcmp(actionRetiree.nomAction, "SUPPRESSION") == OK)
            {
                Suppression(&maMatrice);

                strcpy_s(actionLue.nomAction, "GRAVITE");
                addQueue(&stQueueAction, &actionLue, &dRC);
            }

            if (strcmp(actionRetiree.nomAction, "GRAVITE") == OK)
            {
                Gravite(&maMatrice);
                if (Calcul(&maMatrice, &stQueueAction))
                {
                    //----------------------------------
                    //      stabilisation cascade
                    //----------------------------------
                    strcpy_s(actionLue.nomAction, "CALCUL");
                    addQueue(&stQueueAction, &actionLue, &dRC);
                }
            }
        }

        // =========================================
        //                FIN DE NIVEAU
        // =========================================
        if (victoire(&maMatrice))
        {
            niveau++;
            //--------------------------------
            //      nouveau niveau
            //--------------------------------
            printf("Bien joué! niveau %d !", niveau);
            (void)_getch();
            initQueue(&stQueueAction);
            nbrGelatine = niveau * 10;
            nbrCoupRestants = nbrGelatine * 3;
            initialisationMatrice(&maMatrice);
            Calcul(&maMatrice, &stQueueAction);
            initialisationGelatine(&maMatrice, nbrGelatine);
        }
    }
    if (nbrCoupRestants > 0)
        printf("Vous avez terminé tout les niveaux! bravo!\n");
    else
        printf("Perdu!\n");
    return 0;
}






















    /*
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
    afficherMatrice(&maMatrice);
    printf("Derniere action retiree :\n%s", actionRetiree.nomAction);
    (void)getchar();

}

*/