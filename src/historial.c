#include <stdio.h>
#include <stdlib.h>

#include "../include/historial.h"

// pone la venta en el tope de la pila del cliente
void apilarHistorial(Cliente *cliente, Venta *venta){

    NodoHistorial *nuevo = malloc(sizeof(NodoHistorial));

    if(nuevo == NULL){
        printf("Error al asignar memoria\n");
        return;
    }

    nuevo->venta = venta;
    nuevo->sig = cliente->historial;    // apunta al que era tope
    cliente->historial = nuevo;         // el nuevo pasa a ser el tope
}

// muestra las compras desde la ultima hasta la primera
void mostrarHistorial(Cliente *cliente){

    if(cliente->historial == NULL){
        printf("El cliente no tiene compras\n");
        return;
    }

    printf("\nHistorial de compras de: %s\n\n", cliente->nombre);
    printf("%-6s %-11s %-25s %-8s %-6s %-8s %s\n", "Venta", "Fecha", "Medicamento", "Lote", "Cant.", "Precio", "Subtotal");
    printf("------------------------------------------------------------------------------\n");

    NodoHistorial *actual = cliente->historial;    // empieza en el tope

    // un nodo por cada compra
    while(actual != NULL){
        Venta *venta = actual->venta;
        DetalleVenta *detalle = venta->detalles;

        // una fila por cada medicamento de la compra
        while(detalle != NULL){
            float subtotal = detalle->cantidad * detalle->precioUnitario;

            // el numero y la fecha solo van en la primera fila
            if(detalle == venta->detalles){
                printf("%-6d %-11s ", venta->num, venta->fecha);
            }else{
                printf("%-6s %-11s ", "", "");
            }

            printf("%-25.25s %-8s %-6d %-8.2f %.2f\n", detalle->medicamento->nombre, detalle->lote->codigo, detalle->cantidad, detalle->precioUnitario, subtotal);
            detalle = detalle->sig;
        }

        printf("\n%-6s %-11s %-50s %.2f\n", "", "", "Total de la venta", venta->total);
        printf("------------------------------------------------------------------------------\n");

        actual = actual->sig;
    }
}

// libera la pila del historial del cliente
void liberarHistorial(Cliente *cliente){

    NodoHistorial *actual = cliente->historial;

    while(actual != NULL){
        NodoHistorial *siguiente = actual->sig;
        free(actual);
        actual = siguiente;
    }

    cliente->historial = NULL;

}

