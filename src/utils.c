#include <stdio.h>
#include <stdlib.h>     // system
#include "../include/utils.h"

// Limpiar pantalla
void clean(){
	#ifdef _WIN32
		system("cls");	//SI ES WINDOWS, USA cls
	#else
		system("clear");	//SI ES MAC O LINUX, USA clear
	#endif
}

// Espera un Enter para que se alcance a leer
void pausa(){
    printf("\nPresione Enter para continuar...");
    scanf("%*[^\n]");   // bota lo que sobro en la linea
    getchar();          // consume el Enter anterior
    getchar();          // espera el nuevo Enter
}

// Convierte dd/mm/aaaa en aaaammdd para poder comparar fechas
// Usamos en lotes.c
int fechaANumero(char fecha[]){
    int dia = 0, mes = 0, anio = 0;

    // saca los 3 numeros del texto
    sscanf(fecha, "%d/%d/%d", &dia, &mes, &anio);

    return anio * 10000 + mes * 100 + dia;
}


