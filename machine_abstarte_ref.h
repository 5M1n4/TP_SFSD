#ifndef MACHINEABSTRAITE_H_INCLUDED
#define MACHINEABSTRAITE_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#define MAX 111 //MAX = (8500(taille des blocks - 4(NB) - 4(suivant) ) div sizeof(Tenreg)
#define MAXINDEX 888889 //nombre  des cases dans l'index
#define MAX_BLOC_INDEX 700 //nombre des enregs par blocs dans le fichier de sauvgarde de l'index primaire
#define MAX_BLOC_FORCE 2000 // nombre des enregs par blocs dans dans le fichier de sauvgarde de l'index secondaire

#define NB_REGION_MILITAIRE 6
#define NB_CATEGORIE_GRADE 5
#define NB_FORCE_ARMEE 8
#include "MachineAbstraite.h"
#define YELLOW_COLOR 14


//variables globale

char **nomWilaya, **nomRegion, **nomGrade, **nomForce , **tabNom , **tabPrenom; // tableau pour recuperer les differents noms
static char *tabGrpSang[8] = {"O+", "A+", "B+", "O-", "A-", "AB+", "B-", "AB-"};
static char jrMois[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
 int couleurPrincipale ; // la couleur de programme
 int nombreEcrireDir ;
 int nombreLireDir ;


//1-Declaration des types -------------------------------------------------

typedef struct date
{
    char jour;
    char mois;
    short int annee;
} date;


//Types pour  le fichier LnOF
typedef struct Tentete
{
    int tete;
    int queue;
} Tentete;


typedef struct Tenreg
{
    int matricule;
    char nom[30];
    char prenom[30];
    date dateNaissance;
    char wilaya;
    char groupeSanguin;
    char grade;
    char forceArmee;
    char regionMillitaire;

} Tenreg;

typedef struct Tbloc
{

    Tenreg tab[MAX];
    int suivant;
    int NB;

} Tbloc;







// index Primaire
typedef struct caseIndexPrimaire
{
    int matricule;
    int bloc;
    int dep;

} caseIndexPrimaire;

typedef struct index
{
    caseIndexPrimaire tab[MAXINDEX];
    int taille;

} index;

//fichier de sauvgarde de l'index primaire
typedef struct iEntete
{
    int nbBloc;
} iEntete;

typedef struct fIndex
{
    FILE *f;
    iEntete entete;
} fIndex;

typedef struct tBolcIndex
{
    caseIndexPrimaire tab[MAX_BLOC_INDEX];
    int NB;

} tBlocIndex;



// index Secondaire pour la force Armee 01 , regionMillitaire 02 , categorieGrade 03
typedef struct mallion
{
    int matricule;
    struct mallion *suivant;

} mallion;

typedef struct mallionRech
{
    int bloc;
    int dep;
    struct mallionRech *suivant;

} mallionRech;

typedef struct iBlocForce
{
    int tab[MAX_BLOC_FORCE];
    int NB;
} iBlocForce;



typedef struct LnOF
{
    FILE *f;
    Tentete entete;
    index *indexPrimaire;//index primaire
    mallion *iForceArmee[NB_FORCE_ARMEE]; //indexSec pour la force armme
    mallion *iRegionMilitaire[NB_REGION_MILITAIRE];//indexSec pour la region millitaire
    mallion *iGrade[NB_CATEGORIE_GRADE];//indexSec pour la categorie de grade
} LnOF;

//date de naissance  (annee/mois/jour)


index indexPr;
LnOF Pers;



//2-Declaration des prototypes de la machine abstraite -------------------------------------------------

int entete(LnOF *fichier, int i);
void affEntete(LnOF *fichier, int i, int val);
void ouvrir(LnOF *fichier, char nomF[], char mode);
void fermer(LnOF *fichier);
void lireDir(LnOF *fichier, int i, Tbloc *buf);
void ecrireDir(LnOF *fichier, int i, Tbloc *buf);
int allocBloc(LnOF *fichier);

//3-Les modules de chargement initiale  -------------------------------------------------
int matricule();
char *nom();
char *prenom();
char bissextile(short int annee);
date dateCourante();
date dateNaissance(int minAge, int maxAge);
char *motPure(char mot[]);
char **fichVersTab(char nomf[], int taiMot, int nbMot, int *cpt);
Tenreg personnel();
void rechDichoTab(int valeur, caseIndexPrimaire *tab, int taille, char *trouv, int *k);
void chargementInitial(char nomF[], int n, LnOF *fichier);

//4-Modules pour les index : -------------------------------
void chargerIndexPr(char fichierIndex[], LnOF *fichier);
void sauvIndexPr(char nomIndex[], LnOF *fichier);
void libererLLC(mallion *liste);
void insererLLC(mallion **tete, int matricule);
void supprimerLLC(mallion **tete , int matricule);
char categorieGrade(char grade);
void insererLLC_Rech(mallionRech **liste, int bloc, int dep);
void libererIndexSec(int codeIndex, LnOF *fichier);
void sauvIndexSec(int codeIndex, char nomf[], LnOF *fichier);
void chargerIndexSec(int codeIndex, char *fichierIndex, LnOF *fichier);
void creeIndexSec(char nomf[], LnOF *fichier);
mallionRech *LLC_Rech(int codeRech, int cleRech, LnOF *fichier);
int age(date dateNaiss);
char suppEnr(char nomf[], int matricule, LnOF *fichier);
void suppTabOrd(caseIndexPrimaire *tab, int taille, int pos);
void suppToutEnreg(char nomf[], int codeIndex, int cle, LnOF *fichier);
void fragmenter(LnOF fichier, char nomfich[]);
void consulterCategorie(int codeIndex, int cle, char nomf[], LnOF *fichier);
void afficherEnr(Tenreg e);
void consulterCategorieAge(int codeIndex, int cle, int ageMin, int ageMax, char nomf[], LnOF *fichier);
char modifierChamps(LnOF *fichier, char nomfich[26], char champ, char val, int matri);
void afficherBloc(LnOF *fichier, char nomfich[], int i);
int insertion_LnOF(LnOF *fichier, char nomfich[], Tenreg ENR);






/*fichier de sauvgarde  des fichiers d�ja existants*/
typedef struct fTenreg
{
    char nomf[55];
    char frg;
} fTenreg;
typedef struct fTbloc
{
    fTenreg tab[24];
    int NB;
} fTbloc;

fTbloc fBuf;
fTenreg e1;
char nomFichier[40];

void fCharger(char nomf[], fTbloc *buffer);
void fSauvgarder(char nomf[], fTbloc *buffer);
char fRech(char nomf[], fTbloc buffer, int *pos);
void fInserer(fTenreg e, fTbloc *buffer);
void fSupprimer(char nomf[], fTbloc *buffer);
void fModifier(fTenreg e, fTbloc buffer);

int menu(int max, ...);
int menuTab(int max, char **choix);
void home();
void accueil();
void fichiersExistant();
void creationFichier();
void retour();
void menuPrincipale();
int menuTabFichier(int max, fTenreg *choix);
void afficherFichier(char nomf[]);
char verifierNom(char *n);
char verifierDate(date d);
char verifierMatricule(int M, LnOF fichier);
char matriculeExiste(int M, LnOF fichier);
void scanf2(long long* choix);
void getNumber(char *num);
int getkey(void);
void detailsFichier( LnOF fichier);
void fin();
/*fin*/

#endif // MACHINEABSTRAITE_H_INCLUDED
