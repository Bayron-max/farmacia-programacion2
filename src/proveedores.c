#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/proveedores.h"
#include "../include/utils.h"

// crea un nodo proveedor en memoria
Proveedor *crearProveedor(char ruc[], char nombre[], char telefono[], char correo[]){

    Proveedor *nuevo = malloc(sizeof(Proveedor));

    if(nuevo == NULL){
        printf("Error al asignar memoria\n");
        return NULL;
    }

    strcpy(nuevo->ruc, ruc);
    strcpy(nuevo->nombre, nombre);
    strcpy(nuevo->telefono, telefono);
    strcpy(nuevo->correo, correo);
    nuevo->sig = NULL;

    return nuevo;
}

// inserta al inicio de la lista
Proveedor *insertarProveedor(Proveedor *lista, Proveedor *nuevo){

    nuevo->sig = lista;     // el nuevo apunta al que era primero
    return nuevo;           // el nuevo pasa a ser el primero
}

// recorre la lista buscando el RUC
Proveedor *buscarProveedor(Proveedor *lista, char ruc[]){

    Proveedor *actual = lista;

    while(actual != NULL){
        if(strcmp(actual->ruc, ruc) == 0){
            return actual;
        }
        actual = actual->sig;
    }

    return NULL;
}

// pide los datos y agrega el proveedor
Proveedor *registrarProveedor(Proveedor *lista){

    char ruc[14];
    char nombre[100];
    char telefono[11];
    char correo[60];

    printf("RUC: ");
    char texto[50];
    scanf(" %49[^\n]", texto);

    // el ruc tiene 13 numeros
    while(strlen(texto) != 13 || soloNumeros(texto) == 0){
        printf("RUC no valido, son 13 numeros: ");
        scanf(" %49[^\n]", texto);
    }
    strcpy(ruc, texto);

    // el RUC no se puede repetir
    if(buscarProveedor(lista, ruc) != NULL){
        printf("El proveedor ya existe\n");
        pausa();
        clean();
        return lista;
    }

    printf("Nombre o razon social: ");
    scanf(" %99[^\n]", nombre);

    printf("Telefono: ");
    leerTelefono(telefono);

    printf("Correo: ");
    leerCorreo(correo);

    Proveedor *nuevo = crearProveedor(ruc, nombre, telefono, correo);

    if(nuevo != NULL){
        lista = insertarProveedor(lista, nuevo);
        clean();
        printf("Se registro correctamente.\n\n");
    }

    return lista;
}

// muestra todos los proveedores
void mostrarProveedores(Proveedor *lista){

    if(lista == NULL){
        printf("No hay proveedores\n");
        return;
    }

    printf("%-15s %-30s %-12s %s\n", "RUC", "Nombre", "Telefono", "Correo");
    printf("--------------------------------------------------------------------------------\n");

    Proveedor *actual = lista;

    while(actual != NULL){
        // %-30.30s: ocupa 30 y corta si el nombre es mas largo
        printf("%-15s %-30.30s %-12s %s\n", actual->ruc, actual->nombre, actual->telefono, actual->correo);
        actual = actual->sig;
    }
}

// libera toda la lista de proveedores
void liberarProveedores(Proveedor *lista){

    Proveedor *actual = lista;

    while(actual != NULL){
        Proveedor *siguiente = actual->sig;
        free(actual);
        actual = siguiente;
    }

}

