#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/lotes.h"
#include "../include/utils.h"
#include "../include/medicamentos.h"
#include "../include/proveedores.h"

// crea un nodo lote en memoria
Lote *crearLote(char codigo[], char caducidad[], int cantidad, Proveedor *proveedor){

    Lote *nuevo = malloc(sizeof(Lote));

    if(nuevo == NULL){
        printf("Error al asignar memoria\n");
        return NULL;
    }

    strcpy(nuevo->codigo, codigo);
    strcpy(nuevo->caducidad, caducidad);
    nuevo->cantidad = cantidad;
    nuevo->proveedor = proveedor;
    nuevo->sig = NULL;

    return nuevo;
}

// inserta ordenado: el que vence primero queda al inicio
Lote *insertarLote(Lote *lista, Lote *nuevo){

    //1. Si la lista esta vacia o nuevo vence antes que el primero
    if(lista == NULL || fechaANumero(nuevo->caducidad) < fechaANumero(lista->caducidad)){
        nuevo->sig = lista;
        return nuevo;
    }

    //2. Avanzar mientras el siguiente venza antes o el mismo dia
    Lote *actual = lista;

    while(actual->sig != NULL && fechaANumero(actual->sig->caducidad) <= fechaANumero(nuevo->caducidad)){
        actual = actual->sig;
    }

    //3. Colocar nuevo despues de actual
    nuevo->sig = actual->sig;
    actual->sig = nuevo;

    return lista;
}

// Buscar lote por codigo
Lote *buscarLote(Lote *lista, char codigo[]){

    Lote *actual = lista;

    while(actual != NULL){
        if(strcmp(actual->codigo, codigo) == 0){
            return actual;
        }
        actual = actual->sig;
    }

    return NULL;
}

// Registrar un lote a un medicamento
void registrarLote(Medicamento *raiz, char codigoMedicamento[], Proveedor *listaProveedores){

    char codigo[10];
    char ruc[14];
    char caducidad[11];
    int cantidad = 0;

    //1. Buscar el medicamento
    Medicamento *medicamento = buscarMedicamento(raiz, codigoMedicamento);

    if(medicamento == NULL){
        printf("Medicamento no encontrado\n");
        pausa();
        clean();
        return;
    }

    //2. Buscar el proveedor (debe estar registrado)
    printf("RUC del proveedor: ");
    scanf(" %13s", ruc);

    Proveedor *proveedor = buscarProveedor(listaProveedores, ruc);

    if(proveedor == NULL){
        printf("Proveedor no encontrado, registrelo primero\n");
        pausa();
        clean();
        return;
    }

    //3. El codigo de lote no se repite en el mismo medicamento
    printf("Codigo de lote: ");
    scanf(" %9s", codigo);

    if(buscarLote(medicamento->lotes, codigo) != NULL){
        printf("El lote ya existe\n");
        pausa();
        clean();
        return;
    }

    //4. Pedir los demas datos
    printf("Fecha de caducidad (dd/mm/aaaa): ");
    leerFecha(caducidad);

    printf("Cantidad: ");
    cantidad = leerEntero(1);

    //5. Crear e insertar en la lista del medicamento
    Lote *nuevo = crearLote(codigo, caducidad, cantidad, proveedor);

    if(nuevo == NULL){
        printf("No se pudo insertar\n");
        pausa();
        clean();
    }else{
        medicamento->lotes = insertarLote(medicamento->lotes, nuevo);
        clean();
        printf("Se registro correctamente.\n\n");
    }
}

// Mostrar los lotes de un medicamento
void mostrarLotes(Lote *lista){

    if(lista == NULL){
        printf("No hay lotes\n");
        return;
    }

    printf("%-10s %-12s %-10s %s\n", "Lote", "Caduca", "Cantidad", "Proveedor");
    printf("----------------------------------------------------------------\n");

    Lote *actual = lista;

    while(actual != NULL){
        printf("%-10s %-12s %-10d %-30.30s\n", actual->codigo, actual->caducidad, actual->cantidad, actual->proveedor->nombre);
        actual = actual->sig;
    }
}

// Sumar las cantidades de todos los lotes
int calcularStock(Lote *lista){

    int total = 0;
    Lote *actual = lista;

    while(actual != NULL){
        total = total + actual->cantidad;
        actual = actual->sig;
    }

    return total;
}

// libera toda la lista de lotes
void liberarLotes(Lote *lista){

    Lote *actual = lista;

    while(actual != NULL){
        Lote *siguiente = actual->sig;
        free(actual);
        actual = siguiente;
    }
}


