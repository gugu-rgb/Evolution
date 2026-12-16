#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
#include<string.h>
#include<stdbool.h>

// Numero di individui per ogni generazione
#define N_INDIVIDUI 20

// Numero di caratteri che compongono ogni individuo
#define N_CARATTERI 20

int main(){

	srand(time(NULL));

	// Dichiarazioni delle variabili
	char generazione_1[N_INDIVIDUI][N_CARATTERI + 1]; // N_CARATTERI + 1 per il terminatore nullo finale
	char generazione_temp[N_INDIVIDUI][N_CARATTERI + 1];
	char obiettivo[N_CARATTERI + 1];

	int valore_ascii_min;
	int valore_ascii_max;
	char per_cento;

	int random_char;

	int i;
	int j;
	
	int numero_generazione;
	int punteggio_di_somiglianza_generazione_1[N_INDIVIDUI];

	bool obiettivo_raggiunto;
	

	// Inizializzazioni delle variabili
	per_cento = '%';
	valore_ascii_min = 97;
	valore_ascii_max = 122;
	numero_generazione = 0;
	obiettivo_raggiunto = false;
	for(i=0; i<N_INDIVIDUI; ++i){
		punteggio_di_somiglianza_generazione_1[i] = 0;
	}



	// Generazione dell'obiettivo
	// Pulizia dell'array
	for(i=0; i<=N_CARATTERI; ++i){
		obiettivo[i] = '\0';
	}
	// Generazione dei caratteri casuali
	for(i=0; i<N_CARATTERI; ++i){
		random_char = rand()% (valore_ascii_max - valore_ascii_min + 1) + valore_ascii_min;
		obiettivo[i] = random_char;
	}
	// Stampa dell'obiettivo
	printf("Obiettivo:\n[%s]\n\n",obiettivo);



	do{
	
		// Pulizia degli array della generazione_1
		for(i=0; i<N_INDIVIDUI; ++i){
			for(j=0; j<=N_CARATTERI; ++j){
				generazione_1[i][j] = '\0';
			}
		}
		// Generazione di tutti gli individui della generazione_1
		for(i=0; i<N_INDIVIDUI; ++i){
			for(j=0; j<N_CARATTERI; ++j){
				random_char = rand()% (valore_ascii_max - valore_ascii_min + 1) + valore_ascii_min;
				generazione_1[i][j] = random_char;
			}
		}
		// Assegnazione di un punteggio per somiglianza all'obiettivo ad ogni individuo della generazione_1
		for(i=0; i<N_INDIVIDUI; ++i){
			punteggio_di_somiglianza_generazione_1[i] = 0;
			for(j=0; j<N_CARATTERI; ++j){
				if(generazione_1[i][j] == obiettivo[j]){
					++punteggio_di_somiglianza_generazione_1[i];
				}
			}
			punteggio_di_somiglianza_generazione_1[i] = (float)(punteggio_di_somiglianza_generazione_1[i] / N_CARATTERI) * 100;
			if(punteggio_di_somiglianza_generazione_1[i] == 100){
				obiettivo_raggiunto = true;
			}
		}
		// Lagenerazione e' stata completamente generata, quindi viene aumentato il contatore delle generazioni
		++numero_generazione;
		// Viene stampato il numero di generazione, ogni individuo (con un indice ad esso assegnato) e la sua percentuale di affinita' con l'obiettivo
		printf("Generazione: %d\n",numero_generazione);
		for(i=0; i<N_INDIVIDUI; ++i){
			printf("%d)  [%s]  %d%c\n",(i + 1), generazione_1[i], punteggio_di_somiglianza_generazione_1[i], per_cento);
		}
		
			
	}while(obiettivo_raggiunto == false);

	return 0;
}
