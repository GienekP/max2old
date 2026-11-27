/*--------------------------------------------------------------------*/
/* MAX2OLD                                                            */
/* by GienekP                                                         */
/* (c) 2026                                                           */
/*--------------------------------------------------------------------*/
#include <stdlib.h>
#include <stdio.h>
/*--------------------------------------------------------------------*/
#include "switch.h"
/*--------------------------------------------------------------------*/
typedef unsigned char U8;
/*--------------------------------------------------------------------*/
#define CARMAX (16+1024*1024)
/*--------------------------------------------------------------------*/
U8 *car;
/*--------------------------------------------------------------------*/
void max2old(const char *filein, const char *fileout)
{
	unsigned int i,sum=0,ok=1;
	FILE *pf;
	car=(U8 *)malloc((CARMAX)*sizeof(U8));
	if (car)
	{
		for (i=0; i<CARMAX; i++) {car[i]=0xFF;};
		pf=fopen(filein,"rb");
		if (pf)
		{
			fread(car,sizeof(U8),CARMAX,pf);
			fclose(pf);
			printf("Load \"%s\" - ",filein);
			switch (car[7])
			{
				case 0x4B: {printf("Atarimax 1 MB Flash (new)\n");} break;
				case 0x68: {printf("J(atari)Cart8(kB)\n");} break;
				case 0x69: {printf("J(atari)Cart16(kB)\n");} break;
				case 0x6A: {printf("J(atari)Cart32(kB)\n");} break;
				case 0x6B: {printf("J(atari)Cart64(kB)\n");} break;
				case 0x6C: {printf("J(atari)Cart128(kB)\n");} break;
				case 0x6D: {printf("J(atari)Cart256(kB)\n");} break;
				case 0x6E: {printf("J(atari)Cart512(kB)\n");} break;
				case 0x6F: {printf("J(atari)Cart1024(kB)\n");} break;
				case 0x70: {printf("DCart\n");} break;
				default: {printf("Unknown CAR\n"); ok=0;} break;
			};
			if (ok)
			{
				ok=0;
				for (i=0; i<switch_bin_len; i++)
				{
					ok+=car[CARMAX-switch_bin_len+i];
				};
			};
			if (ok==(switch_bin_len*0xFF))
			{
				for (i=0; i<switch_bin_len; i++)
				{
					car[CARMAX-switch_bin_len+i]=switch_bin[i];
				};	
				car[7]=0x2A;
				for (i=16; i<CARMAX; i++) {sum+=car[i];};
				car[8]=((sum>>24)&0xFF);
				car[9]=((sum>>16)&0xFF);
				car[10]=((sum>>8)&0xFF);
				car[11]=(sum&0xFF);
				pf=fopen(fileout,"wb");
				if (pf)
				{		
					i=fwrite(car,sizeof(U8),CARMAX,pf);
					if (i==CARMAX) {printf("Save \"%s\" - Atarimax 1 MB Flash (old)\n",fileout);};
					fclose(pf);
				};
			}
			else
			{
				printf("No free space\n");
			};
		}
		else
		{
			printf("Load error \"%s\"\n",filein);
		};
		free(car);
		car=NULL;
	}
	else
	{
		printf("Memory error\n");
	};
}
/*--------------------------------------------------------------------*/
int main( int argc, char* argv[] )
{	
	car=NULL;
	printf("MAX2OLD - ver: %s\n",__DATE__);
	if (argc==3)
	{
		max2old(argv[1],argv[2]);
	}
	else
	{
		printf("(c) GienekP\nuse:\nmax2old file.car maxold.car\n");
	};
	return 0;
}
/*--------------------------------------------------------------------*/

