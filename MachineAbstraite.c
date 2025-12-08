#include <stdio.h>
#include <stdlib.h>
#include "MachineAbstraite.h"
#include <conio.h>

int entete(LnOF *fichier, int i)
{

    if (i == 1)
    {
        return fichier->entete.tete;
    }

    else if (i == 2)
    {
        return fichier->entete.queue;
    }

    else
        return -1;
}

void affEntete(LnOF *fichier, int i, int val)
{

    if (i == 1)
        fichier->entete.tete = val;
    else if (i == 2)
        fichier->entete.queue = val;
}

void ouvrir(LnOF *fichier, char *nomF, char mode)
{

    if ((mode == 'N') || (mode == 'n'))
    {

        fichier->f = fopen(nomF, "wb+");

        affEntete(fichier, 1, 1);
        affEntete(fichier, 2, 1);
    }
    else if ((mode == 'A') || (mode == 'a'))
    {
        fichier->f = fopen(nomF, "rb+");
        if (fichier->f != NULL)
            fread(&(fichier->entete), sizeof(Tentete), 1, fichier->f);
    }
    else
        fichier->f = NULL;
}

void fermer(LnOF *fichier)
{

    if (fichier != NULL)
    {
        rewind(fichier->f);
        fwrite(&(fichier->entete), sizeof(Tentete), 1, fichier->f);
        rewind(fichier->f);
        fclose(fichier->f);
    }
}

void lireDir(LnOF *fichier, int i, Tbloc *buf)
{

    fseek(fichier->f, (i - 1) * sizeof(Tbloc) + sizeof(Tentete), SEEK_SET);
    fread(buf, sizeof(Tbloc), 1, fichier->f);
    rewind(fichier->f);
    nombreLireDir++ ;
}

void ecrireDir(LnOF *fichier, int i, Tbloc *buf)
{

    fseek(fichier->f, (i - 1) * sizeof(Tbloc) + sizeof(Tentete), SEEK_SET);
    fwrite(buf, sizeof(Tbloc), 1, fichier->f);
    rewind(fichier->f);
    nombreEcrireDir++;
}

int allocBloc(LnOF *fichier)
{

    Tbloc buf;
    if (fichier->f != NULL)
    {
        lireDir(fichier, entete(fichier, 2), &buf);
        buf.suivant = entete(fichier, 2) + 1;
        ecrireDir(fichier, entete(fichier, 2), &buf);
        buf.NB = 0;
        buf.suivant = -1;

        affEntete(fichier, 2, entete(fichier, 2) + 1);
        ecrireDir(fichier, entete(fichier, 2), &buf);

        return entete(fichier, 2);
    }
    else
        return -1;
}


