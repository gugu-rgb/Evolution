#include<stdio.h>
#include<stdlib.h>
int main(){

	int array[] = {3,2,1,0};
	int temp;
	for(int i=0; i<4; ++i){
		for(int j=1; j<3; ++j){
			if(array[i] > array[j]){
					temp = array[i];
					array[i] = array[j];
					array[j] = temp;
			}	
		}
		printf("%d ",i);
	}
	
	return 0;
}
