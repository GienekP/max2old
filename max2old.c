/*--------------------------------------------------------------------*/
/* MAX2OLD                                                            */
/* by GienekP                                                         */
/* (c) 2025                                                           */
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
void max2old_(const char *filebin, const char *filecar, U8 code)
{
	U8 header[16]={0x43, 0x41, 0x52, 0x54, 0x00, 0x00, 0x00, code,
		           0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00};
	U8 *data;
	unsigned int i,size=0,sum=0;
	FILE *pf;
	data=(U8 *)malloc((CARMAX)*sizeof(U8));
	for (i=0; i<CARMAX; i++) {data[i]=0xFF;};
	pf=fopen(filebin,"rb");
	if (pf)
	{
		i=fread(data,sizeof(U8),CARMAX,pf);
		fclose(pf);
		if (code==0)
		{
			switch (i)
			{
				case (4096*1024): {code=0x3F;} break;
				case (2048*1024): {code=0x40;} break;
				case (512*1024): {code=0x70;} break;
				case (256*1024): {code=0x6D;} break;
				case (128*1024): {code=0x6C;} break;
				case (64*1024): {code=0x6B;} break;
				case (32*1024): {code=0x6A;} break;
				case (16*1024): {code=0x69;} break;
				case (8*1024): {code=0x68;} break;
				default: {code=0x2A;} break;
			};
			header[7]=code;
		};
		switch (code)
		{
			case 0x2A: {size=1024*1024;} break;
			case 0x3F: {size=4096*1024;} break;
			case 0x40: {size=2048*1024;} break;
			case 0x4B: {size=1024*1024;} break;
			case 0x68: {size=8*1024;} break;
			case 0x69: {size=16*1024;} break;
			case 0x6A: {size=32*1024;} break;
			case 0x6B: {size=64*1024;} break;
			case 0x6C: {size=128*1024;} break;
			case 0x6D: {size=256*1024;} break;
			case 0x6E: {size=512*1024;} break;
			case 0x6F: {size=1024*1024;} break;
			case 0x70: {size=512*1024;} break;			
			default: {size=i;} break;
		};
		if (((i+8192)<size) && (code==0x2A))
		{
			for (i=0; i<8192; i++) {data[(size-8192)+i]=data[i];};
		};
		for (i=0; i<size; i++) {sum+=data[i];};
		header[8]=((sum>>24)&0xFF);
		header[9]=((sum>>16)&0xFF);
		header[10]=((sum>>8)&0xFF);
		header[11]=(sum&0xFF);
		pf=fopen(filecar,"wb");
		if (pf)
		{		
			fwrite(header,sizeof(U8),16,pf);
			i=fwrite(data,sizeof(U8),size,pf);
			if (i==size) {printf("Save %ikB of CAR ( 0x%02X )\n",size/1024,(unsigned int)(code));};
			fclose(pf);
		};		
	};
	free(data);
	data=NULL;	
}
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

