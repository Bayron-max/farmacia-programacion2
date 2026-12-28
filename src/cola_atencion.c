#include <stdio.h>
#include <stdlib.h>
#include <string.h>     // strcpy
#include "../include/cola_atencion.h"


void encolar(ColaAtencion *cola, Cliente *cliente, char fecha[]){

    //1. Pedir memoria con malloc
    Turno *nuevo = malloc(sizeof(Turno)); 

    if(nuevo == NULL){
        printf("Error al asignar memoria\n");
        return;
    }

    cola->numTurno++;               //sube el contador
    nuevo->num = cola->numTurno;    //asigna el turno al Turno nuevo
    strcpy(nuevo->fecha, fecha);    //Guardamos la fecha del Turno

    //UNE COLA CON ARBOL
    nuevo->cliente = cliente;       //Turno (cola) apunta al Cliente (ABB) 
    

    //el nuevo entra al final, apunta a NULL
    nuevo->sig = NULL;

    //2. Si cola esta vacia, el nuevo es el primero y el ultimo
    if(cola->inicio == NULL){
        cola->inicio = nuevo;
        cola->fin = nuevo;
    }
    //3. Si ya hay elementos, se engancha detras de 'fin' y 'fin' avanza
    else{
        cola->fin->sig = nuevo;
        cola->fin = nuevo;
    }
}

void mostrarCola(ColaAtencion *cola){
    Turno *actual = cola->inicio;

    // si la cola esta vacia
    if(actual == NULL){
        printf("No hay turnos en la cola\n");
        return;
    }

    // de inicio a fin: [primero] -> [segundo] -> NULL
    while(actual != NULL){
        printf("[Turno %d: %s, %s] -> ", actual->num, actual->cliente->nombre, actual->fecha);
        actual = actual->sig;
    }
    printf("NULL\n");
}

void verSiguiente(ColaAtencion *cola){
    Turno *actual = cola->inicio;

    // 1. si la cola esta vacia
    if(actual == NULL){
        printf("No hay turnos en la cola\n");
        return;
    }

    // 2. imprimir los datos del turno que esta en inicio
    printf("Siguiente: [Turno %d: %s, %s]\n", actual->num, actual->cliente->nombre, actual->fecha);
}






