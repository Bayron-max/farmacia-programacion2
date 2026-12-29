#ifndef TIPOS_H
#define TIPOS_H

// Cliente: cada nodo del ABB, ordenado por cedula
typedef struct Cliente{
    char cedula[11];        // 10 digitos + '\0', identificador unico
    char nombre[100];      
    char direccion[100];
    char telefono[11];      // 10 digitos + '\0'
    char correo[60];
    int estado;             // 1:activo | 0:inactivo

    struct Cliente *izq;    // hijo con cedula menor
    struct Cliente *der;    // hijo con cedula mayor

}Cliente;

// Cola: el primero que entra es el primero que sale
//Turno es cada persona de la fila (el nodo)
typedef struct Turno{
    int num;
    char fecha[11];

    Cliente *cliente;       // cliente que espera, no es una copia

    struct Turno *sig;      // siguiente turno

}Turno;

//ColaAtencion es la fila: sabe quien esta al inicio y quien al final
typedef struct ColaAtencion{
    int numTurno;           // contador de turnos

    Turno *inicio;          // primero en ser atendido
    Turno *fin;             // ultimo en llegar

}ColaAtencion;
// Nota: esto equivale a los dos punteros globales que usabamos en el main

/*================================================================================*/

// Medicamento: cada nodo del ABB, ordenado por codigo
typedef struct Medicamento{
    char codigo[10];
    char nombre[100];
    char principio[100];    // principio activo
    char presentacion[50];
    float precio;
    int stockMinimo;        // para avisar cuando queda poco
    int estado;             // 1:activo | 0:inactivo

    struct Lote *lotes;         // lista de lotes, se define despues

    struct Medicamento *izq;    // hijo con codigo menor
    struct Medicamento *der;    // hijo con codigo mayor

}Medicamento;


#endif