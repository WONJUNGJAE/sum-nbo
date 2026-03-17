#include <stdio.h>
#include <stdint.h>
#include <netinet/in.h>

int main(int a, char* b[]){

	uint32_t wrong[a-1];
	FILE* f[a-1];
	uint32_t correct[a-1];	
	uint32_t total = 0;

	if (a <=1) return 1;

	for(int i=0; i<a-1; i++){
		f[i] = fopen(b[i+1],"rb");
		if(f[i]==NULL) return 1;

		int c = fread(&wrong[i], 4,1,f[i]);
		fclose(f[i]);

		if(c !=1) return 1;

		correct[i] = ntohl(wrong[i]);

	}
	
	for(int j=0; j<a-1; j++){
		if(j==0){
			printf("%d(0x%08x)", correct[j],correct[j]);
		}
		else{
			printf(" + %d(0x%08x)", correct[j],correct[j]);
		}

		total += correct[j];

	}
	
	printf(" = %d(0x%08x)", total, total);
	return 0;

}

