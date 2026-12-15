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

	char individuo[N_INDIVIDUI][LUNGHEZZA_STRINGHE+1];
	char obiettivo[LUNGHEZZA_STRINGHE+1];
	int i,j;
	int random;
	int valore_ascii_massimo = 122;
	int valore_ascii_minimo = 97;
	float numero_somiglianze_individuo[N_INDIVIDUI];
	char per_cento = '%';

	printf("Popolazione iniziale:\n");
	for(i=0; i<N_INDIVIDUI; ++i){
		for(j=0; j<(LUNGHEZZA_STRINGHE+1); ++j){
			individuo[i][j] = '\0';
		}
		for(j=0; j<LUNGHEZZA_STRINGHE; ++j){
			random = rand()%(valore_ascii_massimo - valore_ascii_minimo + 1) + valore_ascii_minimo;
			individuo[i][j] = random;
		}
		individuo[i][LUNGHEZZA_STRINGHE] =  '\0';
		printf("%s\n",individuo[i]);
	}
	printf("\n\n");

	printf("Obiettivo:\n");
	for(i=0; i<(LUNGHEZZA_STRINGHE+1); ++i){
		obiettivo[i] = '\0';
	}
	for(i=0; i<LUNGHEZZA_STRINGHE; ++i){
		random = rand()%(valore_ascii_massimo - valore_ascii_minimo + 1) + valore_ascii_minimo;
		obiettivo[i] = random;
	}
	printf("%s\n",obiettivo);
	printf("\n\n");

	for(i=0; i<N_INDIVIDUI; ++i){
		numero_somiglianze_individuo[i] = 0;
		for(j=0; j<LUNGHEZZA_STRINGHE; ++j){
			if(individuo[i][j] == obiettivo[j]){
				++numero_somiglianze_individuo[i];
			}
		}
		numero_somiglianze_individuo[i] = (float)((numero_somiglianze_individuo[i] / LUNGHEZZA_STRINGHE) * 100);
		printf("%.1f%c\n",numero_somiglianze_individuo[i],per_cento);
	}

	
	
	return 0;
}
