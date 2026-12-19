#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
#include<string.h>
#include<stdbool.h>

// Numero di individui per ogni generazione
#define N_INDIVIDUI 10

// Numero di caratteri che compongono ogni individuo
#define N_CARATTERI 5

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
	int cella_random;
	int numero_percentuale_random;
	bool presenza_candidato_accoppiamento_1;
	bool presenza_candidato_accoppiamento_2;
	int candidato_accoppiamento_1;
	int candidato_accoppiamento_2;
	int accoppiamenti_riusciti;

	int i;
	int j;
	
	int numero_generazione;
	float punteggio_di_somiglianza_generazione_1[N_INDIVIDUI];
	float punteggio_massimo_di_somiglianza_generazione_1;
	float punteggio_massimo_di_somiglianza_totale;

	bool obiettivo_raggiunto;
	int numero_mutazioni[N_INDIVIDUI];
	bool mutazione_genetica;
	int indice_mutazione[N_INDIVIDUI][N_CARATTERI];
	

	// Inizializzazioni delle variabili
	per_cento = '%';
	valore_ascii_min = 97;
	valore_ascii_max = 122;
	numero_generazione = 0;
	obiettivo_raggiunto = false;
	for(i=0; i<N_INDIVIDUI; ++i){
		punteggio_di_somiglianza_generazione_1[i] = 0;
	}
	for(i=0; i<N_INDIVIDUI; ++i){
		numero_mutazioni[i] = 0;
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

	// Pulizia degli array della prima generazione_1
	for(i=0; i<N_INDIVIDUI; ++i){
		for(j=0; j<=N_CARATTERI; ++j){
			generazione_1[i][j] = '\0';
		}
	}
	// Generazione di tutti gli individui della prima generazione_1
	for(i=0; i<N_INDIVIDUI; ++i){
		for(j=0; j<N_CARATTERI; ++j){
			random_char = rand()% (valore_ascii_max - valore_ascii_min + 1) + valore_ascii_min;
			generazione_1[i][j] = random_char;
		}
	}

	do{
		// Assegnazione di un punteggio per somiglianza all'obiettivo ad ogni individuo della generazione_1
		for(i=0; i<N_INDIVIDUI; ++i){
			punteggio_di_somiglianza_generazione_1[i] = 0;
			for(j=0; j<N_CARATTERI; ++j){
				if(generazione_1[i][j] == obiettivo[j]){
					++punteggio_di_somiglianza_generazione_1[i];
				}
			}
			// Trasformazione del punteggio in percentuale
			punteggio_di_somiglianza_generazione_1[i] = (float)(punteggio_di_somiglianza_generazione_1[i] / N_CARATTERI) * 100;
		}
		// Identificazione del punteggio di somiglianza massimo della generazione_1
		punteggio_massimo_di_somiglianza_generazione_1 = 0;
		for(i=0; i<N_INDIVIDUI; ++i){
			if(punteggio_di_somiglianza_generazione_1[i] > punteggio_massimo_di_somiglianza_generazione_1){
				punteggio_massimo_di_somiglianza_generazione_1 = punteggio_di_somiglianza_generazione_1[i];
			}
		}
		// Assegnazione del punteggio massimo di somiglianza totale
		if(punteggio_massimo_di_somiglianza_generazione_1 > punteggio_massimo_di_somiglianza_totale){
			punteggio_massimo_di_somiglianza_totale = punteggio_massimo_di_somiglianza_generazione_1;
		}
		// Lagenerazione e' stata completamente generata, quindi viene aumentato il contatore delle generazioni
		++numero_generazione;
		// Viene stampato il numero di generazione, ogni individuo (con un indice ad esso assegnato), la sua percentuale di affinita' con l'obiettivo e il numero di mutazioni genetiche che ha subito
		printf("\n");
		printf("Generazione: %d | Punteggio massimo di somiglianza della generazione: %.1f | Punteggio di somiglianza massimo totale: %.1f\n",numero_generazione, punteggio_massimo_di_somiglianza_generazione_1,punteggio_massimo_di_somiglianza_totale);
		printf("Individui:\n");
		for(i=0; i<N_INDIVIDUI; ++i){
			printf("%d)  [%s]  %.1f%c | Numero di mutazioni genetiche: %d\n",(i + 1), generazione_1[i], punteggio_di_somiglianza_generazione_1[i], per_cento, numero_mutazioni[i]);
		}
		printf("\n");
		// Viene controllato se l'obiettivo e' stato raggiunto
		if(punteggio_massimo_di_somiglianza_totale == 100){
			obiettivo_raggiunto = true;
		}
		
		if(obiettivo_raggiunto == false){
				// Spostamento di tutti gli individui della generazione_1 nella generazione_temp
				for(i=0; i<N_INDIVIDUI; ++i){
					for(j=0; j<=N_CARATTERI; ++j){
						generazione_temp[i][j] = generazione_1[i][j];
					}
				}

				printf("Accoppiamenti avvenuti tra gli individui di questa generazione:\n");
				// Accoppiamenti
				accoppiamenti_riusciti = 0;
				while(accoppiamenti_riusciti < N_INDIVIDUI){
				
					printf("Indice dell'individuo della generazione successiva generato: %d)   ",(accoppiamenti_riusciti + 1));
					// Designazione degli individui da accoppiare
					// Primo individuo
					presenza_candidato_accoppiamento_1 = false;
					while(presenza_candidato_accoppiamento_1 == false){
						for(i=(N_INDIVIDUI - 1); i>=0; --i){
							numero_percentuale_random = rand()% (100 - 0 + 1);
							if(numero_percentuale_random <= punteggio_di_somiglianza_generazione_1[i]){
								candidato_accoppiamento_1 = i;
								presenza_candidato_accoppiamento_1 = true;
							}
						}
					}
					printf("Primo candidato per l'accoppiamento: %d   ",(candidato_accoppiamento_1+1));
					// Secondo individuo
					presenza_candidato_accoppiamento_2 = false;
					while(presenza_candidato_accoppiamento_2 == false){
						for(i=0; i<N_INDIVIDUI; ++i){
							numero_percentuale_random = rand()% (100 - 0 + 1);
							if((numero_percentuale_random <= punteggio_di_somiglianza_generazione_1[i]) && (i != candidato_accoppiamento_1)){
								candidato_accoppiamento_2 = i;
								presenza_candidato_accoppiamento_2 = true;
							}
						}
					}
					printf("Secondo candidato per l'accoppiamento: %d\n",(candidato_accoppiamento_2+1));
					// Accoppiamento
					cella_random = rand()% ((N_CARATTERI - 2) - 1 + 1) + 1;
					for(i=0; i<cella_random; ++i){
						generazione_1[accoppiamenti_riusciti][i] = generazione_temp[candidato_accoppiamento_1][i]; 
					}
					for(i=cella_random; i<N_CARATTERI; ++i){
						generazione_1[accoppiamenti_riusciti][i] = generazione_temp[candidato_accoppiamento_2][i];
					}
					// Possibilita' di introduzione di una mutazione genetica
					for(i=0; i<N_INDIVIDUI; ++i){
						for(j=0; j<N_CARATTERI; ++j){
							indice_mutazione[i][j] = 0;
						}
					}
					
					mutazione_genetica = rand()% (1 - 0 + 1);
					numero_mutazioni[accoppiamenti_riusciti] = 0;
					while(mutazione_genetica == 1){
						random_char = rand()% (valore_ascii_max - valore_ascii_min + 1) + valore_ascii_min;
						cella_random = rand()% ((N_CARATTERI - 1) - 0 + 1);
						if(indice_mutazione[accoppiamenti_riusciti][cella_random] != 1){
							generazione_1[accoppiamenti_riusciti][cella_random] = random_char;
							indice_mutazione[accoppiamenti_riusciti][cella_random] = 1;
							++numero_mutazioni[accoppiamenti_riusciti];
							if(numero_mutazioni[accoppiamenti_riusciti] < N_CARATTERI){
								mutazione_genetica = rand()% (1 - 0 + 1);
							}
							else{
								mutazione_genetica = 0;
							}
						}
					}
					// Fine accoppiamento
					++accoppiamenti_riusciti;
				}
		}
	}while(obiettivo_raggiunto == false);

	// L'obiettivo e' stato raggiunto
	printf("\nObiettivo raggiunto!\n");

	return 0;
}
