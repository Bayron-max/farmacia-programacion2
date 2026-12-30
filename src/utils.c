#include <stdio.h>      // stdout
#include <stdlib.h>     // system
#include <string.h>     // strlen, strcpy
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

// VALIDAR FECHA
// revisa que la fecha tenga la forma dd/mm/aaaa y que exista
int validarFecha(char fecha[]){

    int dia, mes, anio;

    //1. Deben ser 10 caracteres
    if(strlen(fecha) != 10){
        return 0;
    }

    //2. En las posiciones 2 y 5 va '/', en las demas numeros
    for(int i = 0; i < 10; i++){
        if(i == 2 || i == 5){
            if(fecha[i] != '/'){
                return 0;
            }
        }else if(fecha[i] < '0' || fecha[i] > '9'){
            return 0;
        }
    }

    //3. Separar los 3 numeros
    sscanf(fecha, "%d/%d/%d", &dia, &mes, &anio);

    if(mes < 1 || mes > 12 || anio < 2000){
        return 0;
    }

    //4. Dias que tiene cada mes, de enero a diciembre
    int diasMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // en anio bisiesto febrero tiene 29
    if((anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0){
        diasMes[1] = 29;
    }

    if(dia < 1 || dia > diasMes[mes - 1]){
        return 0;
    }

    return 1;
}

// lee una fecha y la pide otra vez hasta que sea valida
void leerFecha(char fecha[]){

    char texto[50];     // grande para leer toda la linea

    scanf(" %49[^\n]", texto);

    while(validarFecha(texto) == 0){
        printf("Fecha no valida, use dd/mm/aaaa: ");
        scanf(" %49[^\n]", texto);
    }

    strcpy(fecha, texto);
}

// convierte la fecha en una cantidad de dias, para poder restar dos fechas
int fechaADias(char fecha[]){

    int dia = 0, mes = 0, anio = 0;
    int diasMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    sscanf(fecha, "%d/%d/%d", &dia, &mes, &anio);

    // los anios completos, sumando un dia por cada bisiesto
    int total = anio * 365 + anio / 4 - anio / 100 + anio / 400;

    // los meses que ya pasaron de este anio
    for(int i = 0; i < mes - 1; i++){
        total = total + diasMes[i];
    }

    // en enero y febrero el 29 de este anio todavia no pasa
    if(mes <= 2 && ((anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0)){
        total = total - 1;
    }

    return total + dia;
}


