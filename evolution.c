#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>
#include<time.h>

/* L'obiettivo del programma e' di partire da una popolazione iniziale di stringhe generate casualmente, e di far riprodurre le piu' affini ad una stringa obiettivo, mescolandone i geni ed
ed introducendo una componente casuale, fino ad ottenere un esemplare indentico alla stringa obiettivo */

#define N_INDIVIDUI 20
#define LUNGHEZZA_STRINGHE 18

int main(){

	srand(time(NULL));

	char n[N_INDIVIDUI][LUNGHEZZA_STRINGHE+1];
	char obiettivo[LUNGHEZZA_STRINGHE+1];
	int i,j;
	int individuo_percentuale_maggiore;
	int random;
	int valore_ascii_massimo = 122;
	int valore_ascii_minimo = 97;
	float numero_somiglianze_individuo[N_INDIVIDUI];
	char per_cento = '%';

	printf("Obiettivo:\n");
	// Pulizia della stringa vuota
	for(i=0; i<(LUNGHEZZA_STRINGHE+1); ++i){
		obiettivo[i] = '\0';
	}
	// Generazione della stringa casuale
	for(i=0; i<LUNGHEZZA_STRINGHE; ++i){
		random = rand()%(valore_ascii_massimo - valore_ascii_minimo + 1) + valore_ascii_minimo;
		obiettivo[i] = random;
	}
	// Stampa della stringa "obiettivo"
	printf("[%s]\n",obiettivo);
	printf("\n\n");

	printf("Popolazione:\n");
	for(i=0; i<N_INDIVIDUI; ++i){
		// Pulizia della stringha vuota
		for(j=0; j<(LUNGHEZZA_STRINGHE+1); ++j){
			n[i][j] = '\0';
		}
		// Generazione della stringa casuale
		for(j=0; j<LUNGHEZZA_STRINGHE; ++j){
			random = rand()%(valore_ascii_massimo - valore_ascii_minimo + 1) + valore_ascii_minimo;
			n[i][j] = random;
		}
		// Inserimento del carattere nullo alla fine della stringa
		n[i][LUNGHEZZA_STRINGHE] =  '\0';
		// Stampa della stringa "n[i]"
		printf("%d)  [%s]",(i + 1) ,n[i]);
		// Calcolo della percentuale di somiglianza con l'obiettivo
		numero_somiglianze_individuo[i] = 0;
		for(j=0; j<LUNGHEZZA_STRINGHE; ++j){
			if(n[i][j] == obiettivo[j]){
				++numero_somiglianze_individuo[i];
			}
		}
		numero_somiglianze_individuo[i] = (float)((numero_somiglianze_individuo[i] / LUNGHEZZA_STRINGHE) * 100);
		printf("  %.1f%c\n",numero_somiglianze_individuo[i],per_cento);
	}

	/* Identificazione dell'individuo piu' affine all'obiettivo.
	in caso di pareggio viene preso il primo. */
	individuo_percentuale_maggiore = 0;
	for(i=0; i<N_INDIVIDUI; ++i){
		if(numero_somiglianze_individuo[i] < numero_somiglianze_individuo[i + 1]){
			++individuo_percentuale_maggiore;
		}
	}

	int random1, random2;
	int random_bool;
	int random_char;
	int s[N_INDIVIDUI][LUNGHEZZA_STRINGHE+1];

	// Controllo se esiste gia' una stringa uguale all'obiettivo
	if(numero_somiglianze_individuo[individuo_percentuale_maggiore] == 100){
		printf("Obiettivo raggiunto (individuo %d)", individuo_percentuale_maggiore);
		return 0;
	}

	do{
		printf("\n\nPopolazione:\n");
		for (i=0; i<N_INDIVIDUI; ++i){
			// Estrazione del candidato 1 per l'accoppiamento
			do{
				random1 = rand()% ((N_INDIVIDUI - 2) - 0 + 1);
			}while(numero_somiglianze_individuo[random1] > (numero_somiglianze_individuo[individuo_percentuale_maggiore] / 4));
			printf("Random 1: [%d]  ",random1);
			// Estrazione del candidato 2 per l'accoppiamento
			do{
				random2 = rand()% ((N_INDIVIDUI - 2) - 0 + 1);
			}while(random1 == random2);
			printf("Random 2: [%d]  ",random2);

			// Accoppiamento
			random = rand()% (((LUNGHEZZA_STRINGHE - 1) - 1) - 1 + 1) + 1;
			for(j=0; j<random; ++j){
				s[i][j] = n[i][j];	
			}
			for(j=random; j<LUNGHEZZA_STRINGHE; ++j){
				s[i][j] = n[i][j];
			}
			
			// Introduzione di una mutazione genetica
			random_bool = rand()% (1 - 0 + 1);
			while(random_bool == 1){
				random = rand()% ((LUNGHEZZA_STRINGHE -1) - 0 + 1);
				random_char = rand()% (valore_ascii_massimo - valore_ascii_minimo + 1) + valore_ascii_minimo;
				s[i][random] = random_char;
				random_bool = rand()% (1 - 0 + 1);
			}

			// Spostamento degli individui di s (generazione successiva) in n (generazione precedente)
			for(j=0; j<LUNGHEZZA_STRINGHE; ++j){
				n[i][j] = s[i][j];
			}
			
			// Inserimento del carattere nullo alla fine della stringa
			n[i][LUNGHEZZA_STRINGHE] =  '\0';
			
			// Stampa della stringa "n[i]"
			printf("Individuo %d:  [%s]  ",(i + 1) ,n[i]);
			
			// Calcolo della percentuale di somiglianza con l'obiettivo
			numero_somiglianze_individuo[i] = 0;
			for(j=0; j<LUNGHEZZA_STRINGHE; ++j){
				if(n[i][j] == obiettivo[j]){
					++numero_somiglianze_individuo[i];
				}
			}
			numero_somiglianze_individuo[i] = (float)((numero_somiglianze_individuo[i] / LUNGHEZZA_STRINGHE) * 100);
			printf("Percentuale di affinita' con l'obiettivo: %.1f%c\n",numero_somiglianze_individuo[i],per_cento);
		}
		/* Identificazione dell'individuo piu' affine all'obiettivo.
		in caso di pareggio viene preso il primo. */
		individuo_percentuale_maggiore = 0;
		for(i=0; i<N_INDIVIDUI; ++i){
			if(numero_somiglianze_individuo[i] < numero_somiglianze_individuo[i + 1]){
				++individuo_percentuale_maggiore;
			}
		}
	}while(numero_somiglianze_individuo[individuo_percentuale_maggiore] != 100);
	
	printf("Obiettivo raggiunto (individuo %d)", individuo_percentuale_maggiore);
	
	return 0;
}
