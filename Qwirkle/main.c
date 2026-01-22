/**
* \file main.c
*
* \brief Fichier contenant le main de notre projet Qwirkle
*
* \author VIAUD Lea
* \version 1.0
* \date 17/02/2020
*
* Dans ce fichier ce trouve le main permettant de lancer une partie de jeu Qwirkle.
*
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Modele/tuile.h"
#include "Modele/joueur.h"
#include "Modele/partie.h"
#include "Modele/plateau.h"
#ifdef ENABLE_TESTS
#include "Modele/test.h"
#endif
#include "Controleur/message.h"
#include "Vue/affichage_sdl.h"
#include "Controleur/controleur.h"



static void afficher_usage(const char *nom_programme)
{
    printf("Usage: %s [--players N] [--tests]\n", nom_programme);
    printf("Options:\n");
    printf("  --players N   Nombre de joueurs (2-%d)\n", NBJOUEURSMAX);
    printf("  --tests       Lance les tests unitaires (si compilés)\n");
    printf("  -h, --help    Affiche cette aide\n");
}

static int lire_nombre_joueurs(const char *arg, int *valeur)
{
    char *fin = NULL;
    long resultat = strtol(arg, &fin, 10);
    if (fin == arg || *fin != '\0')
    {
        return 0;
    }
    if (resultat < 2 || resultat > NBJOUEURSMAX)
    {
        return 0;
    }
    *valeur = (int)resultat;
    return 1;
}

#ifdef ENABLE_TESTS
static void lancer_tests_unitaires(void)
{
    main_test_regles();
    main_test_gestionSac();
    main_test_joueur();
    main_test_plateau();
    main_test_tuile();
    main_test_score();
    main_test_partie();
}
#else
static void lancer_tests_unitaires(void)
{
    fprintf(stderr, "Les tests unitaires ne sont pas disponibles dans cette compilation.\n");
}
#endif

int main(int argc, char* argv[])
{
    int nb_joueurs = 4;
    int lancer_tests = 0;

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "--players") == 0 && i + 1 < argc)
        {
            if (!lire_nombre_joueurs(argv[i + 1], &nb_joueurs))
            {
                fprintf(stderr, "Nombre de joueurs invalide: %s\n", argv[i + 1]);
                afficher_usage(argv[0]);
                return EXIT_FAILURE;
            }
            i++;
        }
        else if (strcmp(argv[i], "--tests") == 0)
        {
            lancer_tests = 1;
        }
        else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0)
        {
            afficher_usage(argv[0]);
            return EXIT_SUCCESS;
        }
        else
        {
            fprintf(stderr, "Option inconnue: %s\n", argv[i]);
            afficher_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }

    /*! Initialisation des données du Modèle */
   Partie * partie= CommencerPartie(nb_joueurs);
   if (partie == NULL)
   {
       fprintf(stderr, "Erreur: impossible d'initialiser la partie.\n");
       return EXIT_FAILURE;
   }

    /*! Initialisation de l'affichage */
   SDL_Window * window = init_window();
   if (window == NULL)
   {
       fprintf(stderr, "Erreur: impossible d'initialiser la fenêtre SDL.\n");
       action_quitter_partie(partie, NULL, NULL);
       return EXIT_FAILURE;
   }
   SDL_Renderer * renderer =init_renderer(window);
   if (renderer == NULL)
   {
       fprintf(stderr, "Erreur: impossible d'initialiser le renderer SDL.\n");
       action_quitter_partie(partie, window, NULL);
       return EXIT_FAILURE;
   }

     /*! Initialisation de la structure stockant l'état des périphériques */
  Input input=init_input();

    /*! Début de la routine de jeu */
   action_joueur(partie,renderer,&input);

   /*! Libération de la mémoire allouée une fois que le joueur à decider de quitter le jeu Qwirkle et fin de partie*/

   action_quitter_partie(partie,window,renderer);


   /*! Main des tests unitaires */
    if (lancer_tests)
    {
        lancer_tests_unitaires();
    }

    return 0;
}
