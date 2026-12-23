#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#define MAX 50

int pseudoexiste(char Mpseudo[][20] ,char pseudo[],int n){
    for (int i =0; i<n ; i++){
        if (strcmp(Mpseudo[i],pseudo)==0)
            return 1;
    }
    return 0;
 }

int main()
{
    int maxmots=55 ;
    char mots[maxmots][64];
    char saisie[10];
    int choix ;
    int n=2;
    int Tscore [MAX]={17,15};
    char Mpseudo [MAX][20]={"EYA1717","Nourhene"};
    int ordre[MAX];
    int nmotus=2;
    int Tscoremotus [MAX]={14,10};
    char Mpseudomotus [MAX][20]={"EYA1717","Nourhene"};
    int ordremotus[MAX];

    srand(time(NULL));
    do{
        do{
        printf("BIENVENUE AU JEU\n TAPEZ 1 POUR LE JEU DU PENDU\n TAPER 2 POUR LE JEU DE MOTUS\n TAPER 3 POUR QUITTER \n");
        fgets(saisie,sizeof saisie,stdin);
        choix=atoi(saisie);} while (choix!=1 && choix!=2 && choix!=3);

    switch(choix){
        case 1:{
            int choix2;
            int longmot;
            int lmin;
            int lmax;
            int niveau;
            int essais;
            char motchoisit[20];
            char motmasque[20];
            int compteur=0;
            int score=0;

            FILE *f =fopen("mots.txt","r");
            if (f==NULL){
                printf("le fichier mots.txt est introuvable\n");
                break;}

            while (compteur<maxmots && fscanf(f,"%19s", mots[compteur]) == 1){
                compteur++;
            }
            fclose(f);
            if (compteur==0){
                printf("le fichier est vide\n");
                break;}

            char pseudo[20];
            if (n>=MAX){
                printf("le tableau est sature\n");
                break;
            }
            else{
                do{
            printf("donnez votre pseudo: "); //controlle de sasie qui verifie que le pseudo nexiste pas already
            fgets(pseudo, sizeof pseudo,stdin);
            pseudo[strcspn(pseudo,"\n")]='\0';
            if (strlen(pseudo)==0)
             printf("Le pseudo est vide\n");
            else if (pseudoexiste(Mpseudo, pseudo, n))
             printf("Ce pseudo existe deja\n");
                }while (strlen(pseudo)==0 || pseudoexiste(Mpseudo, pseudo, n)==1);

            strcpy(Mpseudo[n],pseudo);
            Tscore[n]=0;
            choix2=1;
            n++;
            }
            //enregistrement des joueurs terminé
            do{
            int nberreur=0;
            int coups;
            int duree;
            int aide=0;
            int mottrouve=0;
            int valide;
            int trouve;
            int t;
            char lettre;
            char lettresaisie[100];

            do{
                printf("CHOISISSEZ LE NIVEAU\n 1. FACILE \n 2. MOYEN \n 3. DIFFICILE \n");
                fgets(saisie,sizeof saisie,stdin);
                niveau=atoi(saisie);
            }while (niveau<1 || niveau>3);

            if (niveau==1){
                coups=9;
                duree=90;
                lmin=3;
                lmax=6;}
            else if (niveau==2){
                coups=7;
                duree=70;
                lmin=5;
                lmax=8;}
            else{
                coups=5;
                duree=50;
                lmin=7;
                lmax=19;}

            essais=0;
            do{
                strcpy(motchoisit,mots[rand()%compteur]);
                longmot=strlen(motchoisit);
                essais++;
            }while ((longmot<lmin || longmot>lmax) && essais<1000);

            for (int i=0;i<longmot;i++){
                motchoisit[i]=toupper(motchoisit[i]);
                motmasque[i]='*';}
            motmasque[longmot]='\0';

            time_t debut ;
            debut= time(NULL);
            int restant=duree;
            char alphabets[27]="ABCDEFGHIJKLMNOPQRSTUVWXYZ";

            while (coups>0 && mottrouve==0 && restant>0){
                trouve=0;
                printf("il vous reste %d coups et %d secondes \n",coups,(duree-(int)difftime(time(NULL),debut)));
                printf("quel est le mot secret?   %s \n",motmasque);

                for (int j=0;j<strlen(alphabets);j++){
                    printf("%c ",alphabets[j]);
                }

                printf("\n(ecrire '?' pour help)\n");
                printf("proposer une lettre: \n");

                do{
                    valide=1;
                    fgets(lettresaisie,sizeof lettresaisie,stdin);
                    lettre = toupper(lettresaisie[0]);
                    if (strlen(lettresaisie)!=2){
                        valide=0;
                        printf("saisie invalide: tapez une seule lettre\n");}
                    else if (lettre=='?'){
                        if (aide==1){
                            valide=0;
                            printf("l'aide est deja utilisee\n");}}
                    else if (lettre<'A' || lettre>'Z'){
                        valide=0;
                        printf("saisie invalide: une lettre alphabetique uniquement\n");}
                    else if (alphabets[lettre-'A']=='-'){
                        valide=0;
                        printf("lettre deja proposee\n");}
                }while (valide==0);

                restant=(duree-(int)difftime(time(NULL),debut));

                if (restant>0){
                    if (lettre=='?'){
                        aide=1;
                        do{
                            t=rand()%(longmot);
                        }while (motmasque[t]!='*');
                        lettre=motchoisit[t];
                        printf("le mot contient la lettre: %c \n",lettre);
                        if (Tscore[n-1]>0)
                            Tscore[n-1]--;
                        trouve=1;
                    }

                    for (int i=0;motchoisit[i]!='\0';i++){
                        if (motchoisit[i]==lettre){
                            motmasque[i]=lettre;
                            trouve=1;}}
                    alphabets[lettre - 'A'] = '-';
                    if (trouve!=1){
                        coups--;
                        nberreur++;}
                    if (strcmp(motchoisit,motmasque)==0){
                        mottrouve=1;}
                }
            }

            if (mottrouve==1){
                printf("felicitations!! vous avez gagnee!\n");
                if (nberreur==0 || nberreur==1)
                    score=4;
                else if (nberreur==2 || nberreur==3)
                    score=3;
                else if (nberreur==4 || nberreur==5)
                    score=2;
                else
                    score=1;
                Tscore[n-1]=Tscore[n-1]+score;
            }
            else{
                if (restant<=0)
                    printf("vous n'avez plus de temps..\n");
                else
                    printf("vous avez perdu..\n");
            }
            printf("le mot etait %s \n" , motchoisit);

            do{
                printf("SCORE= %d \nvoulez vous..?\n 1. REJOUER \n 2. VERIFIER SCORE \n 3. CLASSEMENT \n 4. RETOUR AU MENU PRINCIPAL \n 5. QUITTER L'APPLICATION\n ",Tscore[n-1]);
                fgets(saisie,sizeof saisie,stdin);
                choix2=atoi(saisie);

                if (choix2==2){
                    printf("\n VOTRE SCORE EST %d\n",Tscore[n-1]);}
                else if (choix2==3){
                    int dejapris[MAX]={0};
                    for (int i=0;i<n;i++){
                        int tscoremax=-1;
                        for (int j=0;j<n;j++){
                         if (Tscore[j]>tscoremax && dejapris[j]!=1){
                            tscoremax=Tscore[j];
                            ordre[i]=j;}
                        }
                    dejapris[ordre[i]]=1;
                    }
                    printf("********* CLASSEMENT *********\n********* PSEUDO * SCORE *********\n");
                    for (int k =0;k<n;k++){
                        printf("********* %s  * %d *********\n",Mpseudo[ordre[k]],Tscore[ordre[k]]);}}
            }while (choix2!=1 && choix2!=4 && choix2!=5);
            }while(choix2==1);

            if (choix2==5){
                choix=3;}
        break;}

        case 2:{
            int choix2;
            int longmot;
            int lmin;
            int lmax;
            int niveau;
            int essais;
            char motchoisit[20];
            char motmasque[20];
            int compteur=0;
            int score=0;

            FILE *f =fopen("mots.txt","r");
            if (f==NULL){
                printf("le fichier mots.txt est introuvable\n");
                break;}

            while (compteur<maxmots && fscanf(f,"%19s", mots[compteur]) == 1){
                compteur++;
            }
            fclose(f);
            if (compteur==0){
                printf("le fichier est vide\n");
                break;}

            char pseudo[20];
            if (nmotus>=MAX){
                printf("le tableau est sature\n");
                break;
            }
            else{
                do{
            printf("donnez votre pseudo: "); //controlle de sasie qui verifie que le pseudo nexiste pas already
            fgets(pseudo, sizeof pseudo,stdin);
            pseudo[strcspn(pseudo,"\n")]='\0';
            if (strlen(pseudo)==0)
             printf("Le pseudo est vide\n");
            else if (pseudoexiste(Mpseudomotus, pseudo, nmotus))
             printf("Ce pseudo existe deja\n");
                }while (strlen(pseudo)==0 || pseudoexiste(Mpseudomotus, pseudo, nmotus)==1);

            strcpy(Mpseudomotus[nmotus],pseudo);
            Tscoremotus[nmotus]=0;
            choix2=1;
            nmotus++;
            }
            do{
            int nberreur=0;
            int coups;
            int duree;
            int aide=0;
            int mottrouve=0;
            int valide;
            int lettresseules;
            int trouve;
            int present;
            int t;
            int utilise[20];
            int absente[26]={0};
            char prop[64];
            char malplaces[20];

            do{
                printf("CHOISISSEZ LE NIVEAU\n 1. FACILE \n 2. MOYEN \n 3. DIFFICILE \n");
                fgets(saisie,sizeof saisie,stdin);
                niveau=atoi(saisie);
            }while (niveau<1 || niveau>3);

            if (niveau==1){
                coups=8;
                duree=120;
                lmin=4;
                lmax=5;}
            else if (niveau==2){
                coups=6;
                duree=90;
                lmin=6;
                lmax=7;}
            else{
                coups=5;
                duree=60;
                lmin=8;
                lmax=19;}

            essais=0;
            do{
                strcpy(motchoisit,mots[rand()%compteur]);
                longmot=strlen(motchoisit);
                essais++;
            }while ((longmot<lmin || longmot>lmax) && essais<1000);

            for (int i=0;i<longmot;i++){
                motchoisit[i]=toupper(motchoisit[i]);
                motmasque[i]='-';
                malplaces[i]=' ';}
            motmasque[0]=motchoisit[0];
            motmasque[longmot]='\0';
            malplaces[longmot]='\0';

            time_t debut ;
            debut= time(NULL);
            int restant=duree;

            while (coups>0 && mottrouve==0 && restant>0){
                printf("il vous reste %d tentatives et %d secondes \n",coups,(duree-(int)difftime(time(NULL),debut)));
                printf("lettres absentes: ");
                for (int k=0;k<26;k++){
                    if (absente[k]==1)
                        printf("%c ",'A'+k);
                }
                printf("\n%s [%s] donnez votre proposition composee de %d caracteres (ecrire '?' pour help)\n",motmasque,malplaces,longmot);

                do{
                    valide=1;
                    fgets(prop,sizeof prop,stdin);
                    prop[strcspn(prop,"\n")]='\0';
                    for (int i=0;prop[i]!='\0';i++){
                        prop[i]=toupper(prop[i]);}
                    if (strcmp(prop,"?")==0){
                        if (aide==1){
                            valide=0;
                            printf("l'aide est deja utilisee (aucune tentative consommee)\n");}}
                    else{
                        lettresseules=1;
                        for (int i=0;prop[i]!='\0';i++){
                            if (!isalpha(prop[i]))
                                lettresseules=0;}
                        if (strlen(prop)!=longmot || lettresseules==0){
                            valide=0;
                            printf("proposition invalide: %d lettres exigees, lettres uniquement (aucune tentative consommee)\n",longmot);}
                    }
                }while (valide==0);

                restant=(duree-(int)difftime(time(NULL),debut));

                if (restant>0){
                    if (strcmp(prop,"?")==0){
                        aide=1;
                        do{
                            t=rand()%(longmot);
                        }while (motmasque[t]!='-');
                        motmasque[t]=motchoisit[t];
                        printf("la lettre %c est bien placee en position %d \n",motchoisit[t],t+1);
                        if (Tscoremotus[nmotus-1]>0)
                            Tscoremotus[nmotus-1]--;
                        if (strcmp(motchoisit,motmasque)==0){
                            mottrouve=1;}
                    }
                    else{
                        for (int i=0;i<longmot;i++){
                            utilise[i]=0;
                            malplaces[i]=' ';}
                        for (int i=0;i<longmot;i++){
                            if (prop[i]==motchoisit[i]){
                                motmasque[i]=prop[i];
                                utilise[i]=1;}}
                        for (int i=0;i<longmot;i++){
                            if (prop[i]!=motchoisit[i]){
                                trouve=0;
                                for (int j=0;j<longmot && trouve==0;j++){
                                    if (utilise[j]==0 && motchoisit[j]==prop[i]){
                                        utilise[j]=1;
                                        malplaces[i]=prop[i];
                                        trouve=1;}}
                                if (trouve==0){
                                    present=0;
                                    for (int j=0;j<longmot;j++){
                                        if (motchoisit[j]==prop[i])
                                            present=1;}
                                    if (present==0)
                                        absente[prop[i]-'A']=1;}
                            }
                        }
                        if (strcmp(motchoisit,prop)==0){
                            mottrouve=1;}
                        else{
                            coups--;
                            nberreur++;}
                    }
                }
            }

            if (mottrouve==1){
                if (nberreur==0 || nberreur==1)
                    score=4;
                else if (nberreur==2 || nberreur==3)
                    score=3;
                else if (nberreur==4 || nberreur==5)
                    score=2;
                else
                    score=1;
                Tscoremotus[nmotus-1]=Tscoremotus[nmotus-1]+score;
                printf("BIEN JOUE ! le mot etait %s \n",motchoisit);
            }
            else{
                if (restant<=0)
                    printf("PERDU, vous n'avez plus de temps, le mot a trouver etait %s \n",motchoisit);
                else
                    printf("PERDU, vous n'avez plus de tentatives, le mot a trouver etait %s \n",motchoisit);
            }

            do{
                printf("SCORE= %d \nvoulez vous..?\n 1. REJOUER \n 2. VERIFIER SCORE \n 3. CLASSEMENT \n 4. RETOUR AU MENU PRINCIPAL \n 5. QUITTER L'APPLICATION\n ",Tscoremotus[nmotus-1]);
                fgets(saisie,sizeof saisie,stdin);
                choix2=atoi(saisie);

                if (choix2==2){
                    printf("\n VOTRE SCORE EST %d\n",Tscoremotus[nmotus-1]);}
                else if (choix2==3){
                    int dejapris[MAX]={0};
                    for (int i=0;i<nmotus;i++){
                        int tscoremax=-1;
                        for (int j=0;j<nmotus;j++){
                         if (Tscoremotus[j]>tscoremax && dejapris[j]!=1){
                            tscoremax=Tscoremotus[j];
                            ordremotus[i]=j;}
                        }
                    dejapris[ordremotus[i]]=1;
                    }
                    printf("********* CLASSEMENT *********\n********* PSEUDO * SCORE *********\n");
                    for (int k =0;k<nmotus;k++){
                        printf("********* %s  * %d *********\n",Mpseudomotus[ordremotus[k]],Tscoremotus[ordremotus[k]]);}}
            }while (choix2!=1 && choix2!=4 && choix2!=5);
            }while(choix2==1);

            if (choix2==5){
                choix=3;}
        break;}
    }
    }while(choix!=3);
    printf("AU REVOIR !\n");
    return 0;
}
