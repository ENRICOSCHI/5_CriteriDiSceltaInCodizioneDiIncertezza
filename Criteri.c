#include <stdio.h>

#define MAX_VALUE 9999
#define MIN_VALUE 0

void InserimentoValoriMatrice(int x, int y, int matrice[x][y]);
int CheckValueMiglioreAndReturnAction(int *arr,int sizeRaw);
void riempiArray(int sizeArr,int* arr,int fullOfMax);
int Maximin(int x, int y, int matrice[x][y]);
int Maximax(int x, int y, int matrice[x][y]);
int Huzwicz(int x, int y, int matrice[x][y], int peso);
int SommaPesata(int x, int ValueArrMax,int ValueArrMin, int peso);
int MinMaxRegret(int x, int y, int matrice[x][y]);
int Eccedenze(int x, int y, int matrice[x][y]);

int main(int argc, char **argv)
{
    int x = 0, y = 0;//righe, colonne
    float peso = 2.0f;

    printf("Inserisci numero di righe x:");
    scanf("%d", &x);
    printf("Inserisci numero di colonne y:");
    scanf("%d", &y);

    int matrice[x][y];

    /*int matrice [4][4] = {
        {3, 2, 4, 0},
        {1,0,0,1},
        {2,0,0,0},
        {3,5,7,2}
    };*/
            

    //InizializzoMatriceNulla(x, y, matrice);
    InserimentoValoriMatrice(x, y, matrice);

    printf("Inserisci il peso per il criterio di Huzwicz (tra 0 e 1): ");
    scanf("%f", &peso);

    /* Controllo errori*/
    while(peso < 0.0f || peso > 1.0f){
        printf("Errore! Inserisci un peso valido (tra 0 e 1): ");
        scanf("%f", &peso);
    }

    int azioneMaximin = Maximin(x, y, matrice); //azione migliore con criterio del maximin
    int azioneMaximax = Maximax(x, y, matrice); //azione migliore con criterio del maximax    
    int azioneHuzwicz = Huzwicz(x, y, matrice, (int)(peso * 100)); //azione migliore con criterio di Huzwicz con peso p
    int azioneMinMaxRegret = MinMaxRegret(x, y, matrice); //azione migliore con criterio del MinMax Regret
    int azioneEccedenze = Eccedenze(x, y, matrice); //azione migliore con criterio delle Eccedenze

    printf("\nMatrice dei valori inseriti:\n");

    /* stampo la matrice nella sua forma per intero */
    for(int i = 0; i < x; i++){
        printf("azione %d -> [ ", i+1);
        for (int j = 0; j < y; j++){
            printf("%d ", matrice[i][j]);
        }
        printf("]\n");
    }

    printf("\nRisultati dei criteri di decisione:\n");

    printf("L'azione migliore secondo il criterio del maximin e': %d\n", azioneMaximin);
    printf("L'azione migliore secondo il criterio del maximax e': %d\n", azioneMaximax);
    printf("L'azione migliore secondo il criterio di Huzwicz e': %d\n", azioneHuzwicz);
    printf("L'azione migliore secondo il criterio del MinMax Regret e': %d\n", azioneMinMaxRegret);
    printf("L'azione migliore secondo il criterio delle Eccedenze e': %d\n", azioneEccedenze);

    return 0;
}


/// @brief inizializzo la matrice con valori scelti dall'utente
/// @param x 
/// @param y 
/// @param matrice 
void InserimentoValoriMatrice(int x, int y, int matrice[x][y])
{
    for (int i = 0; i < x; i++)
    {
        for (int j = 0; j < y; j++)
        {
            printf("Inserisci valore per la posizione [%d][%d]: ", i, j);
            scanf("%d", &matrice[i][j]);
            /* controllo errori: NO VALORI NEGATIVI */
            while(matrice[i][j] < 0){
                printf("Errore! Inserisci un valore valido (>= 0) per la posizione [%d][%d]: ", i, j);
                scanf("%d", &matrice[i][j]);
            }
        }
    }
}

/// @brief Check l'azione migliore in un array di valori minimi (int)
/// @param arr 
/// @param sizeRaw 
/// @return ritorno l'azione
int CheckValueMiglioreAndReturnAction(int *arr, int sizeRaw)
{
    int valoreMigliore = arr[0];
    int pos = 0; //posizione del valore migliore (azione)
    for (int i = 0; i < sizeRaw; i++)
    {
        if (arr[i] > valoreMigliore)
        {
            valoreMigliore = arr[i];
            pos = i;
        }
    }
    return pos + 1;//le azioni vanno da 1 a x
}


/// @brief Calcolo del criterio del maximin (prendo il val. migliore tra i peggiori)
/// @param x 
/// @param y 
/// @param matrice 
/// @return azione con valore migliore tra i peggiori
int Maximin(int x, int y, int matrice[x][y])
{
    int arrMin[x]; //array val. min di ogni riga

    riempiArray(x,arrMin,1);

    for(int i = 0; i < x; i++){
        for (int j = 0; j < y; j++){
            if(matrice[i][j] < arrMin[i]){
                arrMin[i] = matrice[i][j];
            }
        }
    }

    return CheckValueMiglioreAndReturnAction(arrMin, x);
}

/// @brief Calcolo del criterio del maximax (prendo il val. migliore tra i migliori)
/// @param x 
/// @param y 
/// @param matrice 
/// @return azione con valore migliore tra i migliori
int Maximax(int x, int y, int matrice[x][y])
{
    int arrMax[x]; //array val. max di ogni riga

    riempiArray(x,arrMax,0);
    
    for(int i = 0; i < x; i++){
        for (int j = 0; j < y; j++){
            if(matrice[i][j] > arrMax[i]){
                arrMax[i] = matrice[i][j];
            }
        }
    }

    return CheckValueMiglioreAndReturnAction(arrMax, x);
}

/// @brief Calcola il criterio di Huzwicz (con peso tra 0 e 1)
/// @param x 
/// @param y 
/// @param matrice 
/// @param peso 
/// @return azione con valore migliore
int Huzwicz(int x, int y, int matrice[x][y], int peso)
{
    int arrMin[x]; //array val. min di ogni riga
    int arrMax[x]; //array val. max di ogni riga
    int arrSommaPesata[x]; //array somme pesate

    riempiArray(x, arrMin, 1); //inizializzo arrMin con valori grandi
    riempiArray(x, arrMax, 0); //inizializzo arrMax con valori piccoli

    /* Inserisco i valori peggiori e migliori nei rispettivi array*/
    for(int i = 0; i< x; i++){
        for(int j = 0; j < y; j++){
            /* prendo il peggiore e lo salvo nell'array */
            if(matrice[i][j] < arrMin[i]){
                arrMin[i] = matrice[i][j];
            }
            /* prendo il migliore e lo salvo nell'array */
            if(matrice[i][j] > arrMax[i]){
                arrMax[i] = matrice[i][j];
            }
        }
    }

    for(int i = 0; i < x; i++){
        arrSommaPesata[i] = SommaPesata(x, arrMax[i], arrMin[i], peso);
    }
    return CheckValueMiglioreAndReturnAction(arrSommaPesata, x);
}

/// @brief Calcolo il criterio MinMax Regret
/// @param x 
/// @param y 
/// @param matrice 
/// @return azione con valore peggiore
int MinMaxRegret(int x, int y, int matrice[x][y])
{
    int arrMax[y]; //array val. max di ogni colonna

    riempiArray(y,arrMax,0);

    for(int j = 0; j < y; j++){
        for (int i = 0; i < x; i++){
            if(matrice[i][j] > arrMax[j]){
                arrMax[j] = matrice[i][j];
            }
        }
    }

    /* creo matrice rimorso colonna per riga */
    int matriceRimorso[x][y];
    for(int j = 0; j < y; j++){
        for(int i = 0; i < x; i++){
            matriceRimorso[i][j] = arrMax[j] - matrice[i][j];
        }
    }

    /* prendo i valori migliori dalla matrice rimorso*/
    int arrMass[x]; //array val. min di ogni riga

    riempiArray(x,arrMass,0);

    for(int i = 0; i < x; i++){
        for (int j = 0; j < y; j++){
            if(matriceRimorso[i][j] > arrMass[i]){
                arrMass[i] = matriceRimorso[i][j];
            }
        }
    }

    /* prendo il valore peggiore dall'array arrMin e indico che azione è */
    int valorePeggiore = arrMass[0];
    int pos = 0; //posizione del valore peggiore (azione)
    for (int i = 0; i < x; i++)
    {
        if (arrMass[i] < valorePeggiore)
        {
            valorePeggiore = arrMass[i];
            pos = i;
        }
    }
    return pos + 1;//le azioni vanno da 1 a x
}

/// @brief Calcola l'eccedenze
/// @param x 
/// @param y 
/// @param matrice 
/// @return ritorno l'azione con valore peggiore
int Eccedenze(int x, int y, int matrice[x][y])
{
    int arrMinCol[y]; //array val. min di ogni colonna

    riempiArray(y,arrMinCol,1);

    for(int j = 0; j < y; j++){
        for (int i = 0; i < x; i++){
            if(matrice[i][j] < arrMinCol[j]){
                arrMinCol[j] = matrice[i][j];
            }
        }
    }

    /* creo matrice eccedenza colonna per riga */
    int matriceEccedenza[x][y];
    for(int j = 0; j < y; j++){
        for(int i = 0; i < x; i++){
            matriceEccedenza[i][j] = matrice[i][j] - arrMinCol[j];
        }
    }

    /* prendo i valori minimi dalla matrice eccedenza */
    int arrMin[x]; //array val. min di ogni riga

    riempiArray(x,arrMin,1);

    for(int i = 0; i < x; i++){
        for (int j = 0; j < y; j++){
            if(matriceEccedenza[i][j] < arrMin[i]){
                arrMin[i] = matriceEccedenza[i][j];
            }
        }
    }
    return CheckValueMiglioreAndReturnAction(arrMin, x);
}


/// @brief Calcola la somma pesata tra i valori massimi e minimi in int (quindi tra 0 e 100)
/// @param x 
/// @param ValueArrMax 
/// @param ValueArrMin 
/// @param peso 
/// @return somma pesata
int SommaPesata(int x, int ValueArrMax,int ValueArrMin, int peso)
{
    return (int) peso * ValueArrMax + (100 - peso) * ValueArrMin;
}

/// @brief Riempo l'array con valori grandi o piccoli
/// @param sizeArr 
/// @param arr 
/// @param fullOfMax 1 per v.Grandi, 0 per v.Piccoli
void riempiArray(int sizeArr,int* arr,int fullOfMax){
    if(fullOfMax == 1){
        for(int i = 0; i < sizeArr; i++){
            arr[i] = MAX_VALUE;
        }
    } else {
        for(int i = 0; i < sizeArr; i++){
            arr[i] = MIN_VALUE;
        }
    }
}
