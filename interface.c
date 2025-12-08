#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <stdarg.h>
#include "MachineAbstraite.h"
#include "conio2.h"
#include <dirent.h>

#define selected_color 0
#define not_selected_color 15
#define not_selected_background 0

int menu(int max, ...)
{
    if (max > 0)
    {

        int choi, a, i, b, d, y;
        char p[50];
        char **choix = NULL;
        choix = malloc(max * sizeof(p));
        va_list marker;
        va_start(marker, max); /* Initialize variable arguments. */
        for (i = 0; i < max; i++)
        {
            choix[i] = va_arg(marker, char *);
        }
        va_end(marker);
        d = wherey();
        y = d;
        textcolor(selected_color);
        textbackground(couleurPrincipale);
        printf("%s\n", choix[0]);
        textbackground(not_selected_background);
        textcolor(not_selected_color);
        for (i = 1; i < max; i++)
        {
            printf("%s\n", choix[i]);
        }
    eticette:
        while ((a = getch()) == 224)
        {
            b = getch();
            if ((b == 80) && (y < d + max - 1))
            {
                gotoxy(1, y);
                textcolor(not_selected_color);
                i = y - d;
                textbackground(not_selected_background);
                printf("%s", choix[i]);
                y++;
                textcolor(selected_color);
                gotoxy(1, y);
                textbackground(couleurPrincipale);
                printf("%s", choix[i + 1]);
            }
            if (b == 72 && y > d)
            {
                gotoxy(1, y);
                textcolor(not_selected_color);
                i = y - d;
                textbackground(not_selected_background);
                printf("%s", choix[i]);
                y--;
                textcolor(selected_color);
                gotoxy(1, y);
                textbackground(couleurPrincipale);
                printf("%s", choix[i - 1]);
            }
        }
        if (a != 13)
            goto eticette;

        choi = y - d;
        textbackground(not_selected_background);
        textcolor(not_selected_color);
        gotoxy(1, d + max);
        return choi + 1;
    }
    else
        return -1;
}

int menuTab(int max, char **choix)
{

    if (max > 0)
    {

        int choi, a, i, b, d, y;

        d = wherey();
        y = d;
        textcolor(couleurPrincipale);
        printf("\t\t\t[ 1]- %s\n", choix[0]);
        textbackground(not_selected_background);
        textcolor(not_selected_color);
        for (i = 1; i < max; i++)
        {
            printf("\t\t\t[%2d]- %s\n", i + 1, choix[i]);
        }
    eticette:
        while ((a = getch()) == 224)
        {
            b = getch();
            if (b == 80 && y < d + max - 1)
            {
                gotoxy(1, y);
                textcolor(not_selected_color);
                i = y - d;
                textbackground(not_selected_background);
                printf("\t\t\t[%2d]- %s\n", i + 1, choix[i]);
                y++;
                textcolor(selected_color);
                gotoxy(1, y);
                textbackground(couleurPrincipale);
                printf("\t\t\t[%2d]- %s\n", i + 2, choix[i + 1]);
            }
            if (b == 72 && y > d)
            {
                gotoxy(1, y);
                textcolor(not_selected_color);
                i = y - d;
                textbackground(not_selected_background);
                printf("\t\t\t[%2d]- %s\n", i + 1, choix[i]);
                y--;
                textcolor(selected_color);
                gotoxy(1, y);
                textbackground(couleurPrincipale);
                printf("\t\t\t[%2d]- %s\n", i, choix[i - 1]);
            }
        }
        if (a != 13)
            goto eticette;

        choi = y - d;
        textbackground(not_selected_background);
        textcolor(not_selected_color);
        gotoxy(1, d + max);
        return choi + 1;
    }
    else
        return -1;
}

int menuTabFichier(int max, fTenreg *choix)
{

    if (max > 0)
    {

        strcpy(choix[max].nomf,"Retour");
        max++;
        int choi, a, i, b, d, y;

        d = wherey();
        y = d;
        textcolor(selected_color);
        textbackground(couleurPrincipale);
        printf("\t\t\t[01]- %s\n", choix[0].nomf);
        textbackground(not_selected_background);
        textcolor(not_selected_color);
        for (i = 1; i < max; i++)
        {
            printf("\t\t\t[%2d]- %s\n", i + 1, choix[i].nomf);
        }

    eticette:
        while ((a = getch()) == 224)
        {
            b = getch();
            if (b == 80 && y < d + max - 1)
            {
                gotoxy(1, y);
                textcolor(not_selected_color);
                i = y - d;
                textbackground(not_selected_background);
                printf("\t\t\t[%2d]- %s\n", i + 1, choix[i].nomf);
                y++;
                textcolor(selected_color);
                gotoxy(1, y);
                textbackground(couleurPrincipale);
                printf("\t\t\t[%2d]- %s\n", i + 2, choix[i + 1].nomf);
            }
            if (b == 72 && y > d)
            {
                gotoxy(1, y);
                textcolor(not_selected_color);
                i = y - d;
                textbackground(not_selected_background);
                printf("\t\t\t[%2d]- %s\n", i + 1, choix[i].nomf);
                y--;
                textcolor(selected_color);
                gotoxy(1, y);
                textbackground(couleurPrincipale);
                printf("\t\t\t[%2d]- %s\n", i, choix[i - 1].nomf);
            }
        }
        if (a != 13)
            goto eticette;

        choi = y - d;
        textbackground(not_selected_background);
        textcolor(not_selected_color);
        gotoxy(1, d + 4);
        return choi + 1;
    }
    else
        return -1;
}

void home()
{

    printf("\n\n\n\n");
    textcolor(YELLOW);
    printf("\t\t\t\t __| |________________________________________________________________________________________________________________| |__\n\t\t\t\t");
    printf("(__   ________________________________________________________________________________________________________________   __)\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |");
    textcolor(WHITE);
    printf("          ___  ___ _                                                                                            ");
    textcolor(YELLOW);
    printf("| |\n\t\t\t\t");
    printf("   | |");
    textcolor(WHITE);
    printf("         / _ \\/ __| |                                                                                           ");
    textcolor(YELLOW);
    printf("| |\n\t\t\t\t");
    printf("   | |");
    textcolor(WHITE);
    printf("        |  __/\\__ \\ |                 Ecole Nationale Superieure d'informatique   (ex INI)                      ");
    textcolor(YELLOW);
    printf("| |\n\t\t\t\t");
    printf("   | |");
    textcolor(WHITE);
    printf("         \\___||___/_|                 Cycle preparatoire integre (2CPI)                                         ");
    textcolor(YELLOW);
    printf("| |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |");
    textcolor(couleurPrincipale);
    printf("        Programe :");
    textcolor(WHITE);
    printf("  Base de donnees de l'armmee national des six regions militaire .                            ");
    textcolor(YELLOW);
    printf("| |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |");
    textcolor(couleurPrincipale);
    printf("        Realise par :");
    textcolor(WHITE);
    printf("     BENBETKA Marouane    TIHAMI Hicham                                                    ");
    textcolor(YELLOW);
    printf("| |\n\t\t\t\t");
    printf("   | |");
    textcolor(WHITE);
    printf("                                 section C Groupe 07                                                            ");
    textcolor(YELLOW);
    printf("| |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |");
    textcolor(couleurPrincipale);
    printf("        Encadre par :");
    textcolor(WHITE);
    printf(" Mr. Kermi Adel                                                                            ");
    textcolor(YELLOW);
    printf("| |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |");
    textcolor(couleurPrincipale);
    printf("        Version :  ");
    textcolor(WHITE);
    printf("15-01-2022                                                                                   ");

    textcolor(YELLOW);
    printf("| |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    printf("   | |");
    textcolor(WHITE);
    printf("                              APPUYER SUR LA TOUCHE ENTREE POUR CONTINUER                                       ");
    textcolor(YELLOW);
    printf("| |\n\t\t\t\t");
    printf(" __| |_______________________________________________________________________________________________________________ | |__\n\t\t\t\t");
    printf("(__   ________________________________________________________________________________________________________________   __)\n\t\t\t\t");
    printf("   | |                                                                                                                | |\n\t\t\t\t");
    gotoxy(1, 1);
    getch();
}

void afficherEnr(Tenreg e)
{

    textcolor(couleurPrincipale);
    printf("|");
    textcolor(WHITE);
    printf("%9d", e.matricule);
    textcolor(couleurPrincipale);
    printf("|");
    textcolor(WHITE);
    printf("%-20s", e.nom);
    textcolor(couleurPrincipale);
    printf("|");
    textcolor(WHITE);
    printf("%-20s", e.prenom);
    textcolor(couleurPrincipale);
    printf("|");
    textcolor(WHITE);
    printf("%2d/%2d/%d", e.dateNaissance.jour, e.dateNaissance.mois, e.dateNaissance.annee);
    textcolor(couleurPrincipale);
    printf("|");
    textcolor(WHITE);
    printf("%-20s", nomWilaya[e.wilaya - 1]);
    textcolor(couleurPrincipale);
    printf("|");
    textcolor(WHITE);
    printf("%-20s", nomGrade[e.grade - 1]);
    textcolor(couleurPrincipale);
    printf("|");
    textcolor(WHITE);
    printf("%-20s", nomForce[e.forceArmee - 1]);
    textcolor(couleurPrincipale);
    printf("|");
    textcolor(WHITE);
    printf("%-20s", nomRegion[e.regionMillitaire - 1]);
    textcolor(couleurPrincipale);
    printf("|");
    textcolor(WHITE);
    printf("%3s", tabGrpSang[e.groupeSanguin - 1]);
    textcolor(couleurPrincipale);
    printf("|\n");
    textcolor(WHITE);
}

void afficherFichier(char *nomf)
{
    LnOF F;
    Tbloc buf;
    int i, j , cptBloc = 0 ;
    char continu[10] ="oui";
    ouvrir(&F, nomf, 'a');
    textcolor(couleurPrincipale);
    printf("\n _________ ____________________ ____________________ __________ ____________________ ____________________ ____________________ ____________________ ___ \n");
    printf("|         |                    |                    |          |                    |                    |                    |                    |   |\n");
    printf("|Matricule|        Nom         |       Prenom       |   Date   |  Wilaya Naissance  |        Grade       |     ForceArmee     |       Region       |ABO|\n");
    printf("|_________|____________________|____________________|__________|____________________|____________________|____________________|____________________|___|\n");
    printf("|         |                    |                    |          |                    |                    |                    |                    |   |\n");
    textcolor(WHITE);
    for (i = 1; i <= entete(&F, 2); i++)
    {
        if((continu[0] == 'o')||(continu[0] == 'O')){
        cptBloc++ ;
        lireDir(&F, i, &buf);
        textbackground(couleurPrincipale);
        textcolor(BLACK);
        printf(" _________ ____________________ ____________________ __________ ____Bloc %-3d_[ NB =%3d ; Suiv =%3d ]_____ ____________________ ____________________ ___ ", i, buf.NB,buf.suivant);
        textbackground(BLACK);
        textcolor(WHITE);
        printf("\n");
        for (j = 0; j < buf.NB; j++)
        {

            afficherEnr(buf.tab[j]);
        }
        if((cptBloc == 8 )&&(i != entete(&F , 2))){
            textcolor(couleurPrincipale);
            printf("|_________|____________________|____________________|__________|____________________|____________________|____________________|____________________|___|\n");
            cptBloc= 0;
            textcolor(YELLOW);
            printf("\n\t>Voulez vouz continuer l'affichage(o/n) :");
            scanf("%s",continu);
        textcolor(WHITE);
        }
        }
    }
    textcolor(couleurPrincipale);
    printf(" _________ ____________________ ____________________ __________ ____________________ ____________________ ____________________ ____________________ ___ \n");
    textcolor(WHITE);
    fermer(&F);
}

void retour()
{
    textcolor(couleurPrincipale);
    printf("\n\n\t\t _____________________________________________________\n");
    printf("\t\t|                                                     |\n");
    printf("\t\t|   ");
    textcolor(YELLOW);
    printf("Appuyer ENTRER pour retourner au MENU PRINCIPAL");
    textcolor(couleurPrincipale);
    printf("   |\n");
    printf("\t\t|_____________________________________________________|\n");

    textcolor(WHITE);
}

void menuPrincipale()
{

    textcolor(couleurPrincipale);
    printf("\n\n");
    printf("     __  __                    _____      _            _             _ \n");
    printf("    |  \\/  |                  |  __ \\    (_)          (_)           | |\n");
    printf("    | \\  / | ___ _ __  _   _  | |__) | __ _ _ __   ___ _ _ __   __ _| |\n");
    printf("    | |\\/| |/ _ \\ '_ \\| | | | |  ___/ '__| | '_ \\ / __| | '_ \\ / _` | |\n");
    printf("    | |  | |  __/ | | | |_| | | |   | |  | | | | | (__| | |_) | (_| | |\n");
    printf("    |_|  |_|\\___|_| |_|\\__,_| |_|   |_|  |_|_| |_|\\___|_| .__/ \\__,_|_|\n");
    printf("                                                        | |            \n");
    printf("                                                        |_|            \n\n");

    textcolor(WHITE);
}

void accueil()
{

    textcolor(couleurPrincipale);
    printf("\n\n");
    printf("     ____                                               _ _ \n");
    printf("    |  _ \\ __ _  __ _  ___     __ _  ___ ___ _   _  ___(_) |\n");
    printf("    | |_) / _` |/ _` |/ _ \\   / _` |/ __/ __| | | |/ _ \\ | |\n");
    printf("    |  __/ (_| | (_| |  __/  | (_| | (_| (__| |_| |  __/ | |    \n");
    printf("    |_|   \\__,_|\\__, |\\___|   \\__,_|\\___\\___|\\__,_|\\___|_|_|\n");
    printf("                |___/                                       \n\n");
    textcolor(WHITE);
}

void fichiersExistant()
{
    textcolor(couleurPrincipale);
    printf("\n\n");
    printf("     _____ _      _     _                           _     _              _       \n");
    printf("    |  ___(_) ___| |__ (_) ___ _ __ ___    _____  _(_)___| |_ __ _ _ __ | |_ ___ \n");
    printf("    | |_  | |/ __| '_ \\| |/ _ \\ '__/ __|  / _ \\ \\/ / / __| __/ _` | '_ \\| __/ __|\n");
    printf("    |  _| | | (__| | | | |  __/ |  \\__ \\ |  __/>  <| \\__ \\ || (_| | | | | |_\\__ \\ \n");
    printf("    |_|   |_|\\___|_| |_|_|\\___|_|  |___/  \\___/_/\\_\\_|___/\\__\\__,_|_| |_|\\__|___/\n\n");

    textcolor(WHITE);
}

void creationFichier()
{
    textcolor(couleurPrincipale);
    printf("\n\n");
    printf("       ____       __       _   _               _____ _      _     _           \n");
    printf("      / ___|_ __ /_/  __ _| |_(_) ___  _ __   |  ___(_) ___| |__ (_) ___ _ __ \n");
    printf("     | |   | '__/ _ \\/ _` | __| |/ _ \\| '_ \\  | |_  | |/ __| '_ \\| |/ _ \\ '__|\n");
    printf("     | |___| | |  __/ (_| | |_| | (_) | | | | |  _| | | (__| | | | |  __/ |   \n");
    printf("      \\____|_|  \\___|\\__,_|\\__|_|\\___/|_| |_| |_|   |_|\\___|_| |_|_|\\___|_|   \n\n");
    textcolor(WHITE);
}

enum //les code numerique des touches du clavier
{
    ENTRER = 13,
    ALPHA_a = 97,
    ALPHA_z = 122,
    ALPHA_A = 65,
    ALPHA_Z = 90,
    KEY_0 = 48,
    KEY_9 = 57,
    BACK_SPACE = 8,
    SPACE_BAR = 32
};

int getkey(void)
{
    int ch;
    clearkeybuf(); //on initialise le buffer
    ch = getch();  //lit immediatement le ch entr�
    return ch;
}

void getNumber(char *num)
{
    int x, y, i = 0, c;
    x = wherex();
    y = wherey();
    do
    {
        gotoxy(x + i, y);
        c = getkey();                             //on enregistre le caractere dans le buffer
        if ((c >= KEY_0 && c <= KEY_9) && i < 10) // (code asci des nombre 1..9)
        {
            num[i] = c;      //on affecte le chiffre a num
            printf("%c", c); // on affiche le caractere
            i++;             //on passe au prochain c
        }
        else if ((c == BACK_SPACE) && (i > 0)) // on supprime un caractere
        {
            gotoxy(x, y);
            i--;
            num[i] = '\0';     //on arrive a la fin de num si on ajoute rien
            printf("%s", num); //on affiche le num sans le caractere supprim�
            gotoxy(x + i, y);
            printf(" "); // on affiche un vide
        }
        else if (c != ENTRER)
            Beep(1000, 250);          //si le caractere n'est pas un chiffre ni un (.) ni un espace ni une suppression
    } while (c != ENTRER || i == 0); // i==0 pour que le num ne soit pas vide
    num[i] = '\0';                   //la fin de num
    gotoxy(1, y + 1);                //on saute un ligne
}
void scanf2(long long *choix)
{
    long long tmp;
    do
    {
        char num[10]; // l'initialisation du num � vide
        sprintf(num, "%s", "");
        int x = wherex();
        int y = wherey();
        getNumber(num);   //on lit le num
        tmp = atoll(num); // chaine vers un un r�el
        if (tmp == 0)     // on verifie si num est un entier
        {
            gotoxy(x, y);
            printf("          ");
            gotoxy(x, y);
        }
    } while (tmp == 0); // on sort du boucle jusqu'a num est un entier positif strictement
    *choix = tmp;
}

void detailsFichier(LnOF fichier)
{
    int couleur = couleurPrincipale;
    int yAxis = wherey();
    printf("\n\n\t");

    textcolor(couleur);
    gotoxy(1,yAxis + 17);
    printf(" _________________________________________________________________________________________________\n|\t\t\t\t\t\t|\t\t\t\t\t\t  |\n");
    printf("|   -Nombre d'acces disque :\t\t\t|\t-Entete de fichier :\t\t\t  |\n");
    printf("|\t\t\t\t\t\t|\t\t\t\t\t\t  |\n|");
    textbackground(BLACK);
    textcolor(WHITE);
    printf("\t> Nombre de lireDir :");
    textcolor(couleur);
    printf(" %3d\t\t|", nombreLireDir);
    textcolor(WHITE);
    printf("\t\t> Indice de premier bloc :");
    textcolor(couleur);
    printf("   %d    |\n|\t", fichier.entete.tete);
    textcolor(WHITE);

    printf("> Nombre de ecrireDir :");
    textcolor(couleur);
    printf("  %3d\t\t|", nombreEcrireDir);
    textcolor(WHITE);
    printf("\t\t> Indice de dernier bloc :");
    textcolor(couleur);
    printf("  %3d   |\n", fichier.entete.queue);
    printf("|_______________________________________________|_________________________________________________|");
    textcolor(WHITE);
    printf("\n\n\n\t\t");


}

void afficherBloc(LnOF *fichier, char nomfich[], int i) // affiche le i eme bloc
{
    clrscr();
    int j = 0;
    Tbloc buf;
    ouvrir(fichier, nomfich, 'a');
    if ((i > 0) && (i <= entete(fichier, 2)))
    {
        lireDir(fichier, i, &buf);
        textcolor(couleurPrincipale);
        printf("\n _________ ____________________ ____________________ __________ ____________________ ____________________ ____________________ ____________________ ___ \n");
        printf("|         |                    |                    |          |                    |                    |                    |                    |   |\n");
        printf("|Matricule|        Nom         |       Prenom       |   Date   |  Wilaya Naissance  |        Grade       |     ForceArmee     |       Region       |ABO|\n");
        printf("|_________|____________________|____________________|__________|____________________|____________________|____________________|____________________|___|\n");
        printf("|         |                    |                    |          |                    |                    |                    |                    |   |\n");
        textbackground(couleurPrincipale);
        textcolor(BLACK);
         printf(" _________ ____________________ ____________________ __________ ____Bloc %-3d_[ NB =%3d ; Suiv =%3d ]_____ ____________________ ____________________ ___ ", i, buf.NB,buf.suivant);
        textbackground(BLACK);
        textcolor(WHITE);
        printf("\n");
        textcolor(WHITE);
        while (j < buf.NB)
        {
            afficherEnr(buf.tab[j]);
            j++;
        }
        textcolor(couleurPrincipale);
        printf("|_________|____________________|____________________|__________|____________________|____________________|____________________|____________________|___|\n");
        textcolor(WHITE);
    }
    fermer(fichier);

}


void fin(){

char AsciiCode = 219;
    textcolor(WHITE);
    printf ("\n\n\tSauvgrade des fichiers en cour  [");
    for  (int i=0; i<=40; i++)
    {
        textcolor(couleurPrincipale);
        printf ("%c",219);Sleep(18);

    }
    textcolor(WHITE);
    printf ("] TERMINE \n\n\n\n");
    Sleep(300);


    textcolor(couleurPrincipale);
    Sleep(150);
     printf("\t\t\t %c%c%c%c%c      %c%c%c%c%c%c  %c%c %c%c%c%c%c%c%c %c%c%c    %c%c %c%c%c%c%c%c%c%c  %c%c%c%c%c%c  %c%c%c%c%c%c%c%c  \n",AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode);Sleep(150);
    printf("\t\t\t%c%c   %c%c     %c%c   %c%c %c%c %c%c      %c%c%c%c   %c%c    %c%c    %c%c    %c%c    %c%c     \n",AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode);Sleep(150);
    printf("\t\t\t%c%c%c%c%c%c%c     %c%c%c%c%c%c  %c%c %c%c%c%c%c   %c%c %c%c  %c%c    %c%c    %c%c    %c%c    %c%c     \n",AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode);Sleep(150);
    printf("\t\t\t%c%c   %c%c     %c%c   %c%c %c%c %c%c      %c%c  %c%c %c%c    %c%c    %c%c    %c%c    %c%c     \n",AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode);Sleep(150);
    printf("\t\t\t%c%c   %c%c     %c%c%c%c%c%c  %c%c %c%c%c%c%c%c%c %c%c   %c%c%c%c    %c%c     %c%c%c%c%c%c     %c%c     \n\n\n\n",AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode,AsciiCode);Sleep(150);

}
