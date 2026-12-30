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

// Mostrar la cola, del primero al ultimo
void mostrarCola(ColaAtencion *cola){

    Turno *actual = cola->inicio;

    // si la cola esta vacia
    if(actual == NULL){
        printf("No hay turnos en la cola\n");
        return;
    }

    printf("Cola de atencion (FIFO): arriba se atiende primero\n\n");
    printf("%-7s %-30s %s\n", "Turno", "Cliente", "Fecha");
    printf("------------------------------------------------\n");

    // de inicio a fin, una fila por turno
    // de inicio a fin: [primero] -> [segundo] -> NULL
    while(actual != NULL){
        printf("%-7d %-30.30s %s\n", actual->num, actual->cliente->nombre, actual->fecha);
        actual = actual->sig;
    }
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

// Atender (descolar)
void atender(ColaAtencion *cola){

    // 1. si la cola esta vacia: avisar y return
    if(cola->inicio == NULL){
        printf("Fila vacia\n");
        return;
    }
    // 2. aux para el primero
    Turno *actual = cola->inicio;

    // 3. inicio avanza al siguiente
    cola->inicio = cola->inicio->sig;

    // 4. Seguridad: si la cola quedo vacia, limpiar tambien 'fin'
    if(cola->inicio == NULL){
        cola->fin = NULL;
    }

    // 5. liberar aux (el cliente NO se libera, sigue en el arbol)
    free(actual);
}

// Comprobacion extra para 5.Eliminar
//impedir que se elimine un cliente que esta esperando, porque su turno quedaria apuntando a memoria liberada.
int estaEnCola(ColaAtencion *cola, Cliente *cliente){

    // 1. aux para el primero
    Turno *actual = cola->inicio;

    // 2. mientras aux no sea NULL:
    while(actual != NULL){

        // Comparamos las dos direcciones para ver si son el mismo cliente
        if(actual->cliente == cliente){
            return 1;
        }
        //avanzar al siguiente
        actual = actual->sig;
    }

    // 3. si termino el recorrido y no encontro
    return 0;
}


// libera toda la cola
void liberarCola(ColaAtencion *cola){

    while(cola->inicio != NULL){
        atender(cola);
    }

}
