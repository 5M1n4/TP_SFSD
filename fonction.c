#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "conio2.h"
#include "MachineAbstraite.h"

// -----------------------------------------
// Modules pour generer des champs aleatoire :
// -----------------------------------------

// 1- generation d'un matricule aleatoire
int matricule()
{
    //il s'agit d'une concatenation de  deux nombre aleatoire entre [111-999]
    return (rand() % (889) + 111) * 1000 + (rand() % (889) + 111);
}
// 2- generation d'un nom aleatoire
char *nom()
{
    int nbCh = rand() % (30 - 4 + 1) + 4;          // nombre de caractere  aleatoire entre [4 - 30]
    char *nom = malloc((nbCh + 1) * sizeof(char)); // alocation dynamique du nom
    char aleaNombre;
    if (nom)
    {
        //generation d'un caractere alphabitique  aleatoire pour chaque case du mot (nom)
        for (int i = 0; i < nbCh; i++)
        {
            aleaNombre = rand() % (26) + 1;
            nom[i] = aleaNombre + 64; //majuscule
        }
        nom[nbCh] = '\0';
    }
    return nom; // fin de nom
}
// 3-generation d'un prenom aleatoire
char *prenom()
{
    int nbCh = rand() % (30 - 4 + 1) + 4;             // nombre de caractere  aleatoire entre [4 - 30]
    char *prenom = malloc((nbCh + 1) * sizeof(char)); // alocation dynamique du nom
    char aleaNombre;
    //generation d'un caractere alphabitique  aleatoire pour chaque case du mot (nom)
    if (prenom)
    {
        prenom[0] = rand() % (26) + 65; //premiere lettre majuscule
        //generation d'un caractere alphabitique  aleatoire pour chaque case du mot (nom)
        for (int i = 1; i < nbCh; i++)
        {
            aleaNombre = rand() % (26) + 1;
            prenom[i] = aleaNombre + 96;
        }
        prenom[nbCh] = '\0'; //fin de prenom
    }
    return prenom;
}
// 4- verifier si l'annee est bissextile
char bissextile(short int annee)
{

    if ((annee % 4) == 0)
    {
        if ((annee % 100) == 0)
        {
            if ((annee % 400) == 0)
            {
                return 1;
            }
            else
            {
                return 0;
            }
        }
        else
        {
            return 1;
        }
    }
    else
    {
        return 0;
    };
}
// 5 - retourne la date actuelle (jr - mois - annee)
date dateCourante()
{

    time_t now;
    time(&now);
    struct tm *local = localtime(&now);
    date x = (date){.jour = local->tm_mday, .mois = local->tm_mon + 1, .annee = local->tm_year + 1900};

    return x;
}
// 6- genere une date de naissance aleatoire d'une personne qui un age entre minAge et maxAge
date dateNaissance(int minAge, int maxAge)
{
    char jrMois[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    short int minAnnee, maxAnnee;
    char maxJour;
    date dateNaissance;

    minAnnee = dateCourante().annee - maxAge; //la borne inf des annee aleatoire
    maxAnnee = dateCourante().annee - minAge; //la borne sup des annee aleatoire

    dateNaissance.annee = rand() % (maxAnnee - minAnnee + 1) + minAnnee;
    dateNaissance.mois = rand() % (12) + 1;

    if (bissextile(dateNaissance.annee) && (dateNaissance.mois == 2))
    {
        maxJour = 29; // si l'annne est bissextile est le mois est fevrier le max des jour est 29
    }
    else
    {
        maxJour = jrMois[dateNaissance.mois - 1]; // sinon on trouve le max des jour dans le tableu jrMois[]
    }
    dateNaissance.jour = rand() % (maxJour) + 1;

    return dateNaissance;
}
// 7- retourne un mot avec seulement des caractere alphabetique
char *motPure(char *mot)
{

    char delimiteurs[] = " /\\\t\n,;:.=*\"(){}<>!?&$1234567890"; //caratere non alphabetique
    return strtok(mot, delimiteurs);
}
// 8- transform un fichier texte utilse comme une base de donnes vers un tableau de nbMot case chaque est une chaine de taille taiMot , cpt est le nombre des cases remplis dans le tableau
char **fichVersTab(char nomf[], int taiMot, int nbMot, int *cpt)
{

    FILE *f = fopen(nomf, "r");
    char mot[taiMot];
    char **tabMot = (char **)malloc(sizeof(char *) * nbMot); //alocation dynamique du tableau
    *cpt = 0;
    if (f != NULL)
    {

        while (!feof(f))
        {

            fgets(mot, 100, f); //recuperer la ligne

            if (motPure(mot) != NULL) //s'il existe un mot dans la ligne
            {
                strcpy(mot, motPure(mot)); // recuperer le motPure
                tabMot[*cpt] = (char *)malloc(sizeof(char) * taiMot);
                strcpy(tabMot[*cpt], mot); //copier le mot dans une case dans tabMot
                *cpt = *cpt + 1;
            }
        }
    }
    fclose(f);
    return tabMot;
}
// 9- generation un enregistrement aleatoire en utilisant les module precedent
Tenreg personnel()
{

    Tenreg e1;
    e1.matricule = matricule();
    strcpy(e1.nom, tabNom[rand() % 300]);       // nom aleatoire d'apres un fichier txt qui contient des noms algeriens
    strcpy(e1.prenom, tabPrenom[rand() % 300]); // prenom aleatoire d'apres un fichier txt qui contient des noms algeriens
    e1.dateNaissance = dateNaissance(19, 81);
    e1.wilaya = rand() % (58) + 1;
    e1.groupeSanguin = rand() % (8) + 1;
    e1.grade = rand() % (17) + 1;
    e1.forceArmee = rand() % (8) + 1;
    e1.regionMillitaire = rand() % (6) + 1;

    return e1;
}
// 10- retourne la categorie de grade d'apres grade donne
char categorieGrade(char grade)
{

    switch (grade)
    {

    case 1:       //General Corp d'armme
    case 2:       //General Major
    case 3:       //General
        return 0; //officiers-generaux ;
        break;
    case 4:       //Colonel
    case 5:       //Lieutenant-colonel
    case 6:       //Commandant
        return 1; //officiers-supperieurs
        break;
    case 7:       //Capitaine
    case 8:       //Lieutenant
    case 9:       //Sous-lieutenant
    case 10:      //Aspirant
        return 2; //officiers
        break;
    case 11:      //Adjudant-chef
    case 12:      //Adjudant
    case 13:      //Sergent-chef
    case 14:      //Sergent
        return 3; //sous-officiers
        break;
    case 15:      //Caporal-chef
    case 16:      //Caporal
    case 17:      //Djoundi
        return 4; // hommes de troupes
        break;
    default:
        return -1; //code Erreur
        break;
    }
}
//11- retourne l'age selon une date de naissance donne
int age(date dateNaiss)
{

    date dateCour = dateCourante();
    int mois[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (dateNaiss.jour > dateCour.jour)
    {
        dateCour.jour = dateCour.jour + mois[dateNaiss.mois - 1];
        dateCour.mois = dateCour.mois - 1;
    }
    if (dateNaiss.mois > dateCour.mois)
    {
        dateCour.annee = dateCour.annee - 1;
        dateCour.mois = dateCour.mois + 12;
    }

    return (dateCour.annee - dateNaiss.annee);
}

// ------------------------------
// Module pour l'index primaire :
// ------------------------------

// 1- une recherche dichotomique standars dans la table d'index selon le matricue
void rechDichoTab(int valeur, caseIndexPrimaire *tab, int taille, char *trouv, int *k)
{

    int bi = 0, bs = taille - 1;
    *trouv = 0;

    while ((bi <= bs) && (!(*trouv)))
    {

        (*k) = (bi + bs) / 2;

        if (tab[(*k)].matricule == valeur)
        {
            *trouv = 1;
        }
        else if (valeur < tab[(*k)].matricule)
        {
            bs = (*k) - 1;
        }
        else
        {
            bi = (*k) + 1;
        }
    }
    if (!trouv)
    {
        (*k) = bi;
    }
}

// 2- une insertion par decalage dans la table d'index
void insererIndex(caseIndexPrimaire valeur, caseIndexPrimaire *tab, int taille)
{

    char stop = 0;
    int k = taille - 1;

    while (k >= 0 && !stop)
    {
        if (valeur.matricule < tab[k].matricule)
        {
            tab[k + 1] = (caseIndexPrimaire){.matricule = tab[k].matricule, .bloc = tab[k].bloc, .dep = tab[k].dep};
            k = k - 1;
        }
        else
        {
            tab[k + 1] = (caseIndexPrimaire){.matricule = valeur.matricule, .bloc = valeur.bloc, .dep = valeur.dep};
            stop = 1;
        }
    }
    if (!stop)
    {
        tab[0] = (caseIndexPrimaire){.matricule = valeur.matricule, .bloc = valeur.bloc, .dep = valeur.dep};
    }
}

// 3- une supression par decalage d'une position dans un tableau ordonne (table d'index)
void suppTabOrd(caseIndexPrimaire *tab, int taille, int pos)
{

    while (pos < taille - 1)
    {
        tab[pos] = tab[pos + 1];
        pos++;
    }
}

// 4- sauvgarde d'index primaire dans un fichier
void sauvIndexPr(char nomIndex[], LnOF *fichier)
{

    fIndex ifichier;
    tBlocIndex buf;
    int j = 0, i = 1;

    ifichier.f = fopen(nomIndex, "wb"); //ouverture en mode nouveau

    if (ifichier.f != NULL)
    {
        fseek(ifichier.f, sizeof(iEntete), SEEK_SET); // fseek vers le premier bloc

        for ( int k = 0  ; k < fichier->indexPrimaire->taille - 1; k++) //parcourir tout l'index
        {

            if (j < MAX_BLOC_INDEX) //bloc non plein
            {
                buf.tab[j] = fichier->indexPrimaire->tab[k];
                j++;
            }
            else //bloc plein
            {
                buf.NB = j;
                fwrite(&buf, sizeof(tBlocIndex), 1, ifichier.f); //ecriture du bloc dans le fichier
                i++;
                buf.tab[0] = fichier->indexPrimaire->tab[k]; ;
                j = 1;
            }
        }
        // ecriture du dernier bloc
        buf.NB = j;
        fwrite(&buf, sizeof(tBlocIndex), 1, ifichier.f);
        // modification de l'entete
        ifichier.entete.nbBloc = i;
        rewind(ifichier.f);
        // ecriture du l'entete dans le fichier
        fwrite(&(ifichier.entete), sizeof(iEntete), 1, ifichier.f);
        fclose(ifichier.f);
    }
}

// 5- chargement d'un ancien index primaire sauvgarde dans un fichierIndex
void chargerIndexPr(char fichierIndex[], LnOF *fichier)
{

    fIndex ifichier;
    tBlocIndex buf;
    int k = 0 ; //position dans la table d'index
    ifichier.f = fopen(fichierIndex, "rb"); //ouverture en mode lecture

    if (ifichier.f != NULL)
    {
        fread(&ifichier.entete, sizeof(iEntete), 1, ifichier.f); //lecture d'entete
        fichier->indexPrimaire->taille = 0;
        for (int iB = 1; iB <= ifichier.entete.nbBloc; iB++) // boucle intraBloc
        {
            fread(&buf, sizeof(tBlocIndex), 1, ifichier.f); //lecture du bloc iB dans buf
            for (int iE = 0; iE < buf.NB; iE++)             //boucle interBloc
            {
                //chargement d'index
                fichier->indexPrimaire->tab[k] = buf.tab[iE] ;
                k++;
                fichier->indexPrimaire->taille = fichier->indexPrimaire->taille + 1;
            }
        }
    }

    fclose(ifichier.f);
}

void chargementInitial(char *nomf, int n, LnOF *fichier)
{

    Tenreg e;
    int i, j, i1;
    Tbloc buf;
    char trouv;
    caseIndexPrimaire val;

    ouvrir(fichier, nomf, 'N');
    i = 1;
    j = 0;

    for (int k = 0; k < n; k++)
    {

        trouv = 1;

        while (trouv)
        {

            e = personnel();

            rechDichoTab(e.matricule, fichier->indexPrimaire->tab, k, &trouv, &i1);
        }

        if (j < MAX)
        {

            buf.tab[j] = e;
            val = (caseIndexPrimaire){.matricule = e.matricule, .bloc = i, .dep = j};

            insererIndex(val, fichier->indexPrimaire->tab, k);
            j++;
        }
        else
        {

            buf.NB = j;

            buf.suivant = i + 1;

            ecrireDir(fichier, i, &buf);

            buf.tab[0] = e;
            i++;
            val = (caseIndexPrimaire){.matricule = e.matricule, .bloc = i, .dep = 0};
            insererIndex(val, fichier->indexPrimaire->tab, k);

            j = 1;
        }
        insererLLC(&(fichier->iForceArmee[(int)e.forceArmee - 1]), e.matricule);

        insererLLC(&(fichier->iRegionMilitaire[(int)e.regionMillitaire - 1]), e.matricule);

        insererLLC(&(fichier->iGrade[(int)categorieGrade(e.grade)]), e.matricule);
    }

    buf.NB = j;
    buf.suivant = -1;
    ecrireDir(fichier, i, &buf);
    affEntete(fichier, 1, 1);
    affEntete(fichier, 2, i);
    fichier->indexPrimaire->taille = n;

    fermer(fichier);
}

// -----------------------------------------------
// Modules pour les LLC  listes lineaires chainees
// -----------------------------------------------

//1- insertion dans le debut d'une liste
void insererLLC(mallion **tete, int matricule)
{
    mallion *p = malloc(sizeof(mallion));
    p->matricule = matricule;
    p->suivant = *tete;
    *tete = p;
}

//2- suppression d'une valeur dans la liste
void supprimerLLC(mallion **tete, int matricule)
{
    mallion *p = *tete, *q = NULL;
    if ((*tete) != NULL)
    {
        while ((p != NULL) && (p->matricule != matricule))
        {
            q = p;
            p = p->suivant;
        }
        if (p != NULL)
        {
            if (p->matricule == matricule)
            {
                if (q == NULL)
                {
                    *tete = (*tete)->suivant;
                    free(p);
                }
                else
                {
                    q->suivant = p->suivant;
                    free(p);
                }
            }
        }
    }
}

//3- liberer l'espace aloue par la liste
void libererLLC(mallion *liste)
{
    mallion *p;
    while (liste != NULL)
    {
        p = liste;
        liste = liste->suivant;
        free(p);
    }
}

//4 transform une liste des matricules vers une liste ordonne decroissante des positions(bloc,dep)
mallionRech *LLC_Rech(int codeIndex, int cleRech, LnOF *fichier)
{

    int max, i, bloc, dep;
    mallion **tabIndex;
    mallionRech *listeRech = NULL;
    switch (codeIndex) //codeIndex :| 01 force | 02 region | 03 CategorieGrade |
    {
        //choisir l'index secondaire selon codeIndex
    case 1:
        max = NB_FORCE_ARMEE;
        tabIndex = fichier->iForceArmee;
        break;
    case 2:
        max = NB_REGION_MILITAIRE;
        tabIndex = fichier->iRegionMilitaire;
        break;
    case 3:
        max = NB_CATEGORIE_GRADE;
        tabIndex = fichier->iGrade;
        break;
    default:
        return NULL;
        break;
    }

    mallion *liste = tabIndex[cleRech - 1]; //choisir la liste des matricules selon la cleRech

    if (cleRech <= max)
    {

        char trouv;
        while (liste != NULL)
        {
            //recherche dichotomique dans l'index primaire ( sur la position des matricule dans le fichier)
            rechDichoTab(liste->matricule, fichier->indexPrimaire->tab, fichier->indexPrimaire->taille, &trouv, &i);

            if (trouv)
            {
                //si le matricule existe en recupre la position et on l'insere dans la nouvelle liste ordonne
                bloc = fichier->indexPrimaire->tab[i].bloc;
                dep = fichier->indexPrimaire->tab[i].dep;
                insererLLC_Rech(&listeRech, bloc, dep);
            }
            else
            {
                //s'il n'existe pas on le supprime
                switch (codeIndex)
                {
                case 1:
                    supprimerLLC(&(fichier->iForceArmee[cleRech]), liste->matricule);
                    break;
                case 2:
                    supprimerLLC(&(fichier->iRegionMilitaire[cleRech]), liste->matricule);
                    break;
                case 3:
                    supprimerLLC(&(fichier->iGrade[cleRech]), liste->matricule);
                    break;
                }
            }

            liste = liste->suivant;
        }
    }
    else
    {
        //cle invalide
        return NULL;
    }

    return listeRech;
}

//5- insertion standars d'une valeur dans une liste ordonne decroissante selon le bloc et le dep
void insererLLC_Rech(mallionRech **liste, int bloc, int dep)
{

    mallionRech *p = *liste, *q = NULL, *nouveau;
    char stop = 0;
    ;
    while ((p != NULL) && (!stop))
    {
        if ((bloc < p->bloc) || ((bloc == p->bloc) && (dep < p->dep)))
        {
            q = p;
            p = p->suivant;
        }
        else
        {
            stop = 1;
        }
    }

    nouveau = malloc(sizeof(mallionRech));
    nouveau->bloc = bloc;
    nouveau->dep = dep;
    if (q == NULL)
    {
        *liste = nouveau;
        (*liste)->suivant = p;
    }
    else
    {
        q->suivant = nouveau;
        nouveau->suivant = p;
    }
}

// -------------------------------------
// Modulee pour les indexs secondaires :
// -------------------------------------

//codeIndex :| 01 force | 02 region | 03 CategorieGrade |

//1- sauvgarder l'index secondaire dens MS
void sauvIndexSec(int codeIndex, char nomf[], LnOF *fichier)
{

    fIndex ifichier;
    iBlocForce buf;
    mallion *liste;

    int max;
    mallion **tabIndex;
    switch (codeIndex) // choisir l'index a sauvgarde selon le condeIndex
    {
    case 1:
        max = NB_FORCE_ARMEE;
        tabIndex = fichier->iForceArmee;
        break;
    case 2:
        max = NB_REGION_MILITAIRE;
        tabIndex = fichier->iRegionMilitaire;
        break;
    case 3:
        max = NB_CATEGORIE_GRADE;
        tabIndex = fichier->iGrade;
        break;
    default:
        return;
        break;
    }

    int matricule, j = 0, i = 1;

    ifichier.f = fopen(nomf, "wb"); //ouverture en mode nouveau
    if (ifichier.f != NULL)
    {
        fseek(ifichier.f, sizeof(iEntete), SEEK_SET);
        for (int k = 0; k < max; k++) // parcours des case du table d'index  [les differentes listes]
        {
            liste = tabIndex[k];
            while (liste != NULL) //parcours d'une liste
            {
                matricule = liste->matricule;
                if (j < MAX_BLOC_FORCE) //bloc non plein
                {
                    buf.tab[j] = matricule;
                    j++;
                }
                else //bloc plein
                {
                    //ecriture du bloc en MS
                    buf.NB = j;
                    fwrite(&buf, sizeof(iBlocForce), 1, ifichier.f);
                    i++;
                    buf.tab[0] = matricule;
                    j = 1;
                }
                liste = liste->suivant;
            }
            //on separe entre les differente liste d'index par la valeur -1
            if (j < MAX_BLOC_FORCE)
            {
                buf.tab[j] = -1;
                j++;
            }
            else
            {
                i++;
                buf.NB = j;
                fwrite(&buf, sizeof(iBlocForce), 1, ifichier.f);
                buf.tab[0] = -1;
                j = 1;
            }
        }

        //ecriture du dernier buffer en MS
        buf.NB = j;
        fwrite(&buf, sizeof(iBlocForce), 1, ifichier.f);
        ifichier.entete.nbBloc = i; //M-a-j d'entete
        rewind(ifichier.f);
        fwrite(&(ifichier.entete), sizeof(iEntete), 1, ifichier.f); //ecriture d'entete
        fclose(ifichier.f);
    }
}

//2- liberer l'index secondaire de la MC
void libererIndexSec(int codeIndex, LnOF *fichier)
{
    mallion *suiv, *cour;
    int max;
    mallion **tabIndex;
    switch (codeIndex) //choisir la table d'index selon le code d'index
    {
    case 1:
        max = NB_FORCE_ARMEE;
        tabIndex = fichier->iForceArmee;
        break;
    case 2:
        max = NB_REGION_MILITAIRE;
        tabIndex = fichier->iRegionMilitaire;
        break;
    case 3:
        max = NB_CATEGORIE_GRADE;
        tabIndex = fichier->iForceArmee;
        break;
    default:
        return;
        break;
    }

    for (int i = 0; i < max; i++) //parcourir toutes les listes
    {
        cour = tabIndex[i];
        while (cour != NULL) //liberer  l'espace alloue par chaque mallion de la liste
        {
            suiv = cour->suivant;
            free(cour);
            cour = suiv;
        }
        tabIndex[i] = NULL;
    }
}

//3- Charger un ancien index secondaire qui a etait sauvgarde dans un fihcier
void chargerIndexSec(int codeIndex, char fichierIndex[], LnOF *fichier)
{


    fIndex ifichier;

    iBlocForce *buf;
    buf = malloc(sizeof(iBlocForce)); //alloue un buffer dynamiquement

    int indice = 0;
    ifichier.f = fopen(fichierIndex, "rb"); //ouverture en mode ancien

    if (ifichier.f != NULL)
    {

        rewind(ifichier.f);
        fread(&(ifichier.entete), sizeof(iEntete), 1, ifichier.f); //lecture d'entete

        for (int i = 1; i <= ifichier.entete.nbBloc; i++) //parcourir les blocs de fichier de sauvgarde
        {

            fread(buf, sizeof(iBlocForce), 1, ifichier.f);

            for (int j = 0; j < buf->NB; j++) //parcour des matricules dans le buf
            {
                if (buf->tab[j] == -1) //changement de liste
                {
                    indice++;
                }
                else // insertion dans la liste
                {

                    switch (codeIndex) //choisir l'index selon le code index
                    {
                        //insertion dans la liste du table d'index
                    case 1:
                        insererLLC(&(fichier->iForceArmee[indice]), buf->tab[j]);
                        break;
                    case 2:
                        insererLLC(&(fichier->iRegionMilitaire[indice]), buf->tab[j]);
                        break;
                    case 3:
                        insererLLC(&(fichier->iGrade[indice]), buf->tab[j]);
                        break;
                    }
                }
            }
        }
    }
    free(buf);
    fclose(ifichier.f);
}

//4- creation des differents index
void creeIndexSec(char nomf[], LnOF *fichier)
{

    int i = 1;
    Tbloc buf;

    ouvrir(fichier, nomf, 'A');
    if (fichier->f != NULL)
    {
        while (i != -1)
        {
            lireDir(fichier, i, &buf);

            for (int j = 0; j < buf.NB; j++)
            {

                insererLLC(&(fichier->iForceArmee[(int)buf.tab[j].forceArmee - 1]), buf.tab[j].matricule);

                insererLLC(&(fichier->iRegionMilitaire[(int)buf.tab[j].regionMillitaire - 1]), buf.tab[j].matricule);

                insererLLC(&(fichier->iGrade[(int)categorieGrade(buf.tab[j].grade)]), buf.tab[j].matricule);
            }
            i = buf.suivant;
        }
        fermer(fichier);
    }
}

// -------------------------------------
// Modulee pour le fichier LnOF PERSONNEL_ANP_DZ.bin :
// -------------------------------------

//1- supprimer un enregistrement donne par matricule
char suppEnr(char nomf[], int matricule, LnOF *fichier)
{
    char trouv;
    int i, j, nbBloc, derMatricule, pos;
    Tbloc buf;
    caseIndexPrimaire val;

    ouvrir(fichier, nomf, 'A');

    if (fichier->f == NULL)
    {
        return 1;
    } //code Erreur dans l'ouverture

    //recherche du matricule dans le fichier
    rechDichoTab(matricule, fichier->indexPrimaire->tab, fichier->indexPrimaire->taille, &trouv, &pos);

    if (!trouv)
    {
        return 2; // code Erreur , Matricule n'existe pas
    }

    val = fichier->indexPrimaire->tab[pos]; //recuperation d'enreg

    i = val.bloc; // bloc ou il se trouve
    j = val.dep;  // dep  dans le bloc

    nbBloc = entete(fichier, 2); //nombre d'enreg

    Tenreg e, enrSupp;

    if (i == nbBloc) //l'enreg recherche se trouv au dernier bloc
    {

        lireDir(fichier, i, &buf);
        enrSupp = buf.tab[j];
        buf.tab[j] = buf.tab[buf.NB - 1]; //ecraser l'enrg supprime paar le dernier enreg
        derMatricule = buf.tab[buf.NB - 1].matricule;
        buf.NB--;
        if (buf.NB == 0) // bloc devient vide
        {

            affEntete(fichier, 2, nbBloc - 1); // modification d'indice du dernier bloc dans l'entete
            if (entete(fichier, 2) != 0)       // si le fichier n'est pas vide
            {
                // le nouveau dernier bloc (son suivant doit etre -1)
                lireDir(fichier, nbBloc - 1, &buf);
                buf.suivant = -1;
                ecrireDir(fichier, nbBloc - 1, &buf);
            }
        }
        else // bloc non vide
        {
            ecrireDir(fichier, nbBloc, &buf);
        }
    }
    else //l'enreg recherche ne se trouv pas au dernier bloc
    {

        lireDir(fichier, nbBloc, &buf); //lecture de dernier bloc

        e = buf.tab[buf.NB - 1];    //sauvgarde du dernier enreg
        derMatricule = e.matricule; // sauvgarde du matricule du dernier enreg
        buf.NB--;
        if (buf.NB == 0) //bloc vide
        {

            affEntete(fichier, 2, nbBloc - 1); //modification du l'indice du dernier bloc
            if (entete(fichier, 2) != 0)       //fichier non  vide
            {
                lireDir(fichier, nbBloc - 1, &buf);
                buf.suivant = -1;
                ecrireDir(fichier, nbBloc - 1, &buf);
            }
        }
        else //bloc non vide
        {
            ecrireDir(fichier, nbBloc, &buf);
        }

        lireDir(fichier, i, &buf); //bloc ou se trouve l'enreg a supprime
        enrSupp = buf.tab[j];
        buf.tab[j] = e; //ecraser l'enreg par le dernier
        ecrireDir(fichier, i, &buf);
    }

    //suppression dans la table d'index
    suppTabOrd(fichier->indexPrimaire->tab, fichier->indexPrimaire->taille, pos);
    // modification du dernier enreg (le bloc et le dep ont etait change)
    rechDichoTab(derMatricule, fichier->indexPrimaire->tab, fichier->indexPrimaire->taille, &trouv, &pos);
    if (trouv)
    {
        fichier->indexPrimaire->tab[pos] = (caseIndexPrimaire){.matricule = derMatricule, .bloc = i, .dep = j};
        fichier->indexPrimaire->taille--;
    }

    //suppression dans les indexs secondaires
    supprimerLLC(&(fichier->iForceArmee[enrSupp.forceArmee]), enrSupp.matricule);
    supprimerLLC(&(fichier->iRegionMilitaire[enrSupp.regionMillitaire]), enrSupp.matricule);
    supprimerLLC(&(fichier->iGrade[categorieGrade(enrSupp.grade)]), enrSupp.matricule);

    return 0;
}

//2- supprimer tous les enrg relatif une categorie donne d'un attribut donne
//example : suppression de tous les enrg relatif a Armme de terre ( codeIndex =1  force armme , cle = 1 Armme de terre)
void suppToutEnreg(char nomf[], int codeIndex, int cle, LnOF *fichier)
{
    int i, j, nbBloc, pos, matriculeModif, matriculeSupr;
    char trouv;

    ouvrir(fichier, nomf, 'A');
    nbBloc = entete(fichier, 2);

    //generation d'une liste ordonne en ordre decroissant selon la position (bloc , dep) des enrgs a supprime
    mallionRech *liste = LLC_Rech(codeIndex, cle, fichier);

    Tbloc buf1, buf2;
    lireDir(fichier, nbBloc, &buf2); //lecture de dernier bloc

    while (liste != NULL)
    {

        i = liste->bloc;
        lireDir(fichier, i, &buf1);

        while ((liste != NULL) && (i == liste->bloc))
        {
            //suppression de tous les enregs selectioné qui se trouve dans le bloc i

            j = liste->dep;
            matriculeSupr = buf1.tab[j].matricule;

            //supression dans l'index secondaire
            supprimerLLC(&(fichier->iForceArmee[buf1.tab[j].forceArmee - 1]), matriculeSupr);
            supprimerLLC(&(fichier->iRegionMilitaire[buf1.tab[j].regionMillitaire - 1]), matriculeSupr);
            supprimerLLC(&(fichier->iGrade[categorieGrade(buf1.tab[j].grade)]), matriculeSupr);

            buf1.tab[j] = buf2.tab[buf2.NB - 1];
            buf2.NB--;
            if (i == nbBloc)
            {
                //si l'enrg supprime se trouve dans le dernier bloc
                buf1.NB = buf2.NB;
                buf2.tab[j] = buf2.tab[buf2.NB];
            }

            matriculeModif = buf1.tab[j].matricule;

            if (buf2.NB == 0) //bloc non vide
            {
                nbBloc--;
                lireDir(fichier, nbBloc, &buf2);
                buf2.suivant = -1;
            }

            liste = liste->suivant;

            //modification dans l'index  du l'ancie dernier enreg dans le fichier  :
            rechDichoTab(matriculeModif, fichier->indexPrimaire->tab, fichier->indexPrimaire->taille, &trouv, &pos);
            fichier->indexPrimaire->tab[pos] = (caseIndexPrimaire){.matricule = matriculeModif, .bloc = i, .dep = j};
            //suppression dans l'index du l'enreg supprime
            rechDichoTab(matriculeSupr, fichier->indexPrimaire->tab, fichier->indexPrimaire->taille, &trouv, &pos);
            suppTabOrd(fichier->indexPrimaire->tab, fichier->indexPrimaire->taille, pos);
            fichier->indexPrimaire->taille--;
        } // fin tq on est dans le meme bloc

        if (buf1.NB != 0) //bloc non vide
        {

            ecrireDir(fichier, i, &buf1);
        }
    } //fin de suppression

    if (buf2.NB != 0) //bloc non vide
    {
        ecrireDir(fichier, nbBloc, &buf2);
    }
    affEntete(fichier, 2, nbBloc); //modification d'entete

    //liberer la liste supprimer d'index secondaire
    switch (codeIndex)
    {
    case 1:
        libererLLC(fichier->iForceArmee[cle - 1]);
        fichier->iForceArmee[cle - 1] = NULL;
        break;
    case 2:
        libererLLC(fichier->iRegionMilitaire[cle - 1]);
        fichier->iRegionMilitaire[cle - 1] = NULL;
        break;
    case 3:
        libererLLC(fichier->iGrade[cle - 1]);
        fichier->iGrade[cle - 1] = NULL;
        break;
    }
    fermer(fichier);
}

void fragmenter(LnOF fichier, char nomfich[])
{
    Tbloc buf, *buf1, *buf2, *buf3, *buf4, *buf5, *buf6;
    char nomf[40] = ".\\Fichiers_Fragmente\\";
    buf1 = malloc(sizeof(Tbloc));
    buf2 = malloc(sizeof(Tbloc));
    buf3 = malloc(sizeof(Tbloc));
    buf4 = malloc(sizeof(Tbloc));
    buf5 = malloc(sizeof(Tbloc));
    buf6 = malloc(sizeof(Tbloc));

    LnOF F1, F2, F3, F4, F5, F6;

    int j = 0, j1 = 0, j2 = 0, j3 = 0, j4 = 0, j5 = 0, j6 = 0;

    ouvrir(&fichier, nomfich, 'a');
    strcat(nomf, "F1.bin");
    ouvrir(&F1, nomf, 'n');
    strcpy(nomf, ".\\Fichiers_Fragmente\\");
    strcat(nomf, "F2.bin");
    ouvrir(&F2, nomf, 'n');
    strcpy(nomf, ".\\Fichiers_Fragmente\\");
    strcat(nomf, "F3.bin");
    ouvrir(&F3, nomf, 'n');
    strcpy(nomf, ".\\Fichiers_Fragmente\\");
    strcat(nomf, "F4.bin");
    ouvrir(&F4, nomf, 'n');
    strcpy(nomf, ".\\Fichiers_Fragmente\\");
    strcat(nomf, "F5.bin");
    ouvrir(&F5, nomf, 'n');
    strcpy(nomf, ".\\Fichiers_Fragmente\\");
    strcat(nomf, "F6.bin");
    ouvrir(&F6, nomf, 'n');
    strcpy(nomf, ".\\Fichiers_Fragmente\\");
    int i1 = entete(&F1, 1), i2 = entete(&F2, 1),
        i3 = entete(&F3, 1), i4 = entete(&F4, 1),
        i5 = entete(&F5, 1), i6 = entete(&F6, 1);

    if (fichier.f == NULL)
    {
        return;
    }

    else
    {
        buf.suivant = entete(&fichier, 1);
        while (buf.suivant != -1)
        {
            lireDir(&fichier, buf.suivant, &buf);
            j = 0;

            while (j < buf.NB)
            {

                switch (buf.tab[j].regionMillitaire)
                {

                case 1:

                    if (j1 < MAX)
                    {
                        buf1->tab[j1] = buf.tab[j];
                        j1++;
                    }
                    else
                    {
                        buf1->NB = MAX;
                        buf1->suivant = i1 + 1;
                        ecrireDir(&F1, i1, buf1);
                        i1++;
                        buf1->tab[0] = buf.tab[j];
                        j1 = 1;
                    }
                    break;
                case 2:

                    if (j2 < MAX)
                    {
                        buf2->tab[j2] = buf.tab[j];
                        j2++;
                    }
                    else
                    {
                        buf2->NB = MAX;
                        buf2->suivant = i2 + 1;
                        ecrireDir(&F2, i2, buf2);
                        i2++;
                        buf2->tab[0] = buf.tab[j];
                        j2 = 1;
                    }
                    break;
                case 3:
                    if (j3 < MAX)
                    {
                        buf3->tab[j3] = buf.tab[j];
                        j3++;
                    }
                    else
                    {
                        buf3->NB = MAX;
                        buf3->suivant = i3 + 1;
                        ecrireDir(&F3, i3, buf3);
                        i3++;
                        buf3->tab[0] = buf.tab[j];
                        j3 = 1;
                    }
                    break;
                case 4:
                    if (j4 < MAX)
                    {
                        buf4->tab[j4] = buf.tab[j];
                        j4++;
                    }
                    else
                    {
                        buf4->NB = MAX;
                        buf4->suivant = i4 + 1;
                        ecrireDir(&F4, i4, buf4);
                        i4++;
                        buf4->tab[0] = buf.tab[j];
                        j4 = 1;
                    }
                    break;
                case 5:
                    if (j5 < MAX)
                    {
                        buf5->tab[j5] = buf.tab[j];
                        j5++;
                    }
                    else
                    {
                        buf5->NB = MAX;
                        buf5->suivant = i5 + 1;
                        ecrireDir(&F5, i5, buf5);
                        i5++;
                        buf5->tab[0] = buf.tab[j];
                        j5 = 1;
                    }
                    break;
                case 6:
                    if (j6 < MAX)
                    {
                        buf6->tab[j6] = buf.tab[j];
                        j6++;
                    }
                    else
                    {
                        buf6->NB = MAX;
                        buf6->suivant = i6 + 1;
                        ecrireDir(&F6, i6, buf6);
                        i6++;
                        buf6->tab[0] = buf.tab[j];
                        j6 = 1;
                    }
                    break;
                }
                j++;
            }
        }
    }
    buf1->suivant = -1;
    buf2->suivant = -1;
    buf3->suivant = -1;
    buf4->suivant = -1;
    buf5->suivant = -1;
    buf6->suivant = -1;

    buf1->NB = j1;
    buf2->NB = j2;
    buf3->NB = j3;
    buf4->NB = j4;
    buf5->NB = j5;
    buf6->NB = j6;

    ecrireDir(&F1, i1, buf1);
    ecrireDir(&F2, i2, buf2);
    ecrireDir(&F3, i3, buf3);
    ecrireDir(&F4, i4, buf4);
    ecrireDir(&F5, i5, buf5);
    ecrireDir(&F6, i6, buf6);

    affEntete(&F1, 2, i1);
    affEntete(&F2, 2, i2);
    affEntete(&F3, 2, i3);
    affEntete(&F4, 2, i4);
    affEntete(&F5, 2, i5);
    affEntete(&F6, 2, i6);

    fermer(&fichier);
    fermer(&F1);
    fermer(&F2);
    fermer(&F3);
    fermer(&F4);
    fermer(&F5);
    fermer(&F6);

    free(buf1);
    free(buf2);
    free(buf3);
    free(buf4);
    free(buf5);
    free(buf6);
}

void consulterCategorie(int codeIndex, int cle, char nomf[], LnOF *fichier)
{

    mallionRech *liste = NULL;

    ouvrir(fichier, nomf, 'A');

    liste = LLC_Rech(codeIndex, cle, fichier);

    int i, j;

    Tbloc buf;
    while (liste != NULL)
    {

        i = liste->bloc;

        lireDir(fichier, i, &buf);
        while ((liste != NULL) && (i == liste->bloc))
        {
            j = liste->dep;
            afficherEnr(buf.tab[j]);
            liste = liste->suivant;
        }
    }
    fermer(fichier);
}

void consulterCategorieAge(int codeIndex, int cle, int ageMin, int ageMax, char nomf[], LnOF *fichier)
{

    mallionRech *liste;

    ouvrir(fichier, nomf, 'A');

    liste = LLC_Rech(codeIndex, cle, fichier);

    int i, j ;
    if(ageMax < ageMin){
        i = ageMin;
        ageMin = ageMax ;
        ageMax = i ;
    }
    Tbloc buf;
    while (liste != NULL)
    {

        i = liste->bloc;
        lireDir(fichier, i, &buf);
        while ((liste != NULL) && (i == liste->bloc))
        {
            j = liste->dep;
            if ((age(buf.tab[j].dateNaissance) >= ageMin) && (age(buf.tab[j].dateNaissance) <= ageMax))
            {
                afficherEnr(buf.tab[j]);
            }

            liste = liste->suivant;
        }
    }
    fermer(fichier);
}

int insertion_LnOF(LnOF *fichier, char nomfich[], Tenreg ENR)
{
    char trouv;
    int pos;
    Tbloc buf;
    caseIndexPrimaire val;
    ouvrir(fichier, nomfich, 'a');

    if (fichier->f == NULL)
    {
        return 1;
    } //erreur
    rechDichoTab(ENR.matricule, fichier->indexPrimaire->tab, fichier->indexPrimaire->taille, &trouv, &pos);
    if (trouv)
    {
        fermer(fichier);
        return 2;
    } // données existe déja

    pos = entete(fichier, 2);
    lireDir(fichier, pos, &buf);
    if (buf.NB == MAX)
    {
        pos = allocBloc(fichier);
        buf.NB = 1;
        buf.tab[0] = ENR;
        ecrireDir(fichier, pos, &buf);
        val = (caseIndexPrimaire){.bloc = entete(fichier, 2), .dep = 0, .matricule = ENR.matricule};
        insererIndex(val, fichier->indexPrimaire->tab, fichier->indexPrimaire->taille);
        fichier->indexPrimaire->taille++;
    }
    else
    {
        buf.NB = buf.NB + 1;
        buf.tab[buf.NB - 1] = ENR;
        ecrireDir(fichier, pos, &buf);
        val = (caseIndexPrimaire){.bloc = entete(fichier, 2), .dep = buf.NB - 1, .matricule = ENR.matricule};
        insererIndex(val, fichier->indexPrimaire->tab, fichier->indexPrimaire->taille);
        fichier->indexPrimaire->taille++;
    }
    insererLLC(&(fichier->iForceArmee[ENR.forceArmee - 1]), ENR.matricule);
    insererLLC(&(fichier->iRegionMilitaire[ENR.regionMillitaire - 1]), ENR.matricule);
    insererLLC(&(fichier->iGrade[categorieGrade(ENR.grade)]), ENR.matricule);
    fermer(fichier);
    return 0; //insertion correcte
}

char modifierChamps(LnOF *fichier, char nomfich[26], char codeIndex, char val, int matricule)
{
    char trouve;
    int pos;
    Tbloc buf;
    ouvrir(fichier, nomfich, 'a');
    if (fichier->f == NULL)
    {
        return 1; //erreur
    }
    rechDichoTab(matricule, fichier->indexPrimaire->tab, fichier->indexPrimaire->taille, &trouve, &pos);
    if (!trouve)
    {
        fermer(fichier);
        return 2; // matricule n'existe pas
    }
    lireDir(fichier, fichier->indexPrimaire->tab[pos].bloc, &buf);
    switch (codeIndex)
    {
    case 1:
        supprimerLLC(&(fichier->iForceArmee[buf.tab[fichier->indexPrimaire->tab[pos].dep].forceArmee - 1]), matricule);
        buf.tab[fichier->indexPrimaire->tab[pos].dep].forceArmee = val;
        insererLLC(&(fichier->iForceArmee[val - 1]), matricule);
        break;
    case 2:
        supprimerLLC(&(fichier->iRegionMilitaire[buf.tab[fichier->indexPrimaire->tab[pos].dep].regionMillitaire - 1]), matricule);
        buf.tab[fichier->indexPrimaire->tab[pos].dep].regionMillitaire = val;
        insererLLC(&(fichier->iRegionMilitaire[val - 1]), matricule);
        break;
    case 3:
        supprimerLLC(&(fichier->iGrade[categorieGrade(buf.tab[fichier->indexPrimaire->tab[pos].dep].forceArmee)]), matricule);
        buf.tab[fichier->indexPrimaire->tab[pos].dep].grade = val;
        insererLLC(&(fichier->iGrade[categorieGrade(val)]), matricule);
        break;
    default:
        fermer(fichier);
        return 3; //le champs ne peux pas etre modifier
        break;
    }
    ecrireDir(fichier, fichier->indexPrimaire->tab[pos].bloc, &buf);
    fermer(fichier);
    return 0; //modification avec success
}

void fCharger(char *nomf, fTbloc *buffer)
{
    printf("Hello");
    FILE *f1 = fopen(nomf, "rb+"), *g;
    char pathFichier[40] = ".\\Fichiers_Binaire\\";
    int k;
    if (f1 != NULL)
    {
        rewind(f1);
        fread(buffer, sizeof(fTbloc), 1, f1);
        k = 0;
        while (k < buffer->NB)
        {
            strcat(pathFichier, buffer->tab[k].nomf);
            g = fopen(pathFichier, "rb+");
            strcpy(pathFichier, ".\\Fichiers_Binaire\\");
            printf("%s", buffer->tab[k].nomf);
            if (!g)
            {

                fSupprimer(buffer->tab[k].nomf, buffer);
            }
            else
            {
                fclose(g);
                k++;
            }
        }
    }
    fclose(f1);
}

void fSauvgarder(char *nomf, fTbloc *buffer)
{

    FILE *f1 = fopen(nomf, "wb+");
    if (f1 != NULL)
    {
        rewind(f1);
        fwrite(buffer, sizeof(fTbloc), 1, f1);
        fclose(f1);
    }
}

char fRech(char *nomf, fTbloc buffer, int *pos)
{
    int k = 0;
    char trouv = 0;
    while (k < buffer.NB && !trouv)
    {
        if (!strcmp(buffer.tab[k].nomf, nomf))
        {
            trouv = 1;
        }
        else
        {
            k++;
        }
    }
    *pos = k;
    return trouv;
}

void fInserer(fTenreg e, fTbloc *buffer)
{

    int position;

    if (!fRech(e.nomf, *buffer, &position))
    {
        buffer->tab[buffer->NB] = e;
        buffer->NB++;
    }
    else
    {
        buffer->tab[position] = e;
    }
}
void fSupprimer(char *nomf, fTbloc *buffer)
{
    int l;
    if (fRech(nomf, *buffer, &l))
    {

        while (l < buffer->NB - 1)
        {
            buffer->tab[l] = buffer->tab[l + 1];
            l++;
        }
        buffer->NB--;
    }
}

void fModifier(fTenreg e, fTbloc buffer)
{
    int k;
    if (fRech(e.nomf, buffer, &k))
    {
        buffer.tab[k].frg = e.frg;
    }
}

char verifierDate(date d)
{
    int i;
    i = age(d);
    if (i <= 81 && i >= 19)
    {
        return 1;
    }
    else
        return 0;
}
char verifierNom(char *n)
{
    if (strlen(n) <= 30 && strlen(n) >= 4)
    {
        return 1;
    }
    else
        return 0;
}
char verifierMatricule(int M, LnOF fichier)
{
    char x;
    int pos;
    if ((M > 999999) || (M < 111111))
        return 0;
    rechDichoTab(M, fichier.indexPrimaire->tab, fichier.indexPrimaire->taille, &x, &pos);
    if (x)
    {
        return 0;
    }

    return 1;
}
char matriculeExiste(int M, LnOF fichier)
{
    char x;
    int pos;
    rechDichoTab(M, fichier.indexPrimaire->tab, fichier.indexPrimaire->taille, &x, &pos);
    return x;
}
