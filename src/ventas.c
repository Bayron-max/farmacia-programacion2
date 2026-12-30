#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/ventas.h"
#include "../include/utils.h"

// crea una venta vacia, sin detalles
Venta *crearVenta(char fecha[], Cliente *cliente){

    Venta *nueva = malloc(sizeof(Venta));

    if(nueva == NULL){
        printf("Error al asignar memoria\n");
        return NULL;
    }

    nueva->num = 0;             // el numero se pone al confirmar
    strcpy(nueva->fecha, fecha);
    nueva->total = 0;
    nueva->cliente = cliente;
    nueva->detalles = NULL;
    nueva->sig = NULL;

    return nueva;
}

// crea una linea de la venta
DetalleVenta *crearDetalle(Medicamento *medicamento, Lote *lote, int cantidad){

    DetalleVenta *nuevo = malloc(sizeof(DetalleVenta));

    if(nuevo == NULL){
        printf("Error al asignar memoria\n");
        return NULL;
    }

    nuevo->medicamento = medicamento;
    nuevo->lote = lote;
    nuevo->cantidad = cantidad;
    nuevo->precioUnitario = medicamento->precio;    // se copia el precio actual
    nuevo->sig = NULL;

    return nuevo;
}

// agrega el detalle al final y suma al total
void agregarDetalle(Venta *venta, DetalleVenta *nuevo){

    //1. Si es el primer detalle
    if(venta->detalles == NULL){
        venta->detalles = nuevo;
    }
    //2. Si no, avanzar hasta el ultimo
    else{
        DetalleVenta *actual = venta->detalles;

        while(actual->sig != NULL){
            actual = actual->sig;
        }
        actual->sig = nuevo;
    }

    //3. Sumar al total
    venta->total = venta->total + nuevo->cantidad * nuevo->precioUnitario;
}

// guarda la venta confirmada al final de la lista, como en encolar
void agregarVenta(ListaVentas *ventas, Venta *nueva){

    //1. Darle su numero
    ventas->numVenta = ventas->numVenta + 1;
    nueva->num = ventas->numVenta;

    //2. Colocarla al final
    if(ventas->inicio == NULL){
        ventas->inicio = nueva;
        ventas->fin = nueva;
    }else{
        ventas->fin->sig = nueva;
        ventas->fin = nueva;
    }
}

// cuanto de ese lote ya esta anotado en esta venta
int cantidadEnVenta(Venta *venta, Lote *lote){

    int total = 0;
    DetalleVenta *actual = venta->detalles;

    while(actual != NULL){
        if(actual->lote == lote){
            total = total + actual->cantidad;
        }
        actual = actual->sig;
    }

    return total;
}

// unidades que aun se pueden vender, sin contar lotes caducados
int stockDisponible(Venta *venta, Medicamento *medicamento){

    int total = 0;
    Lote *lote = medicamento->lotes;

    while(lote != NULL){
        if(fechaANumero(lote->caducidad) >= fechaANumero(venta->fecha)){
            total = total + lote->cantidad - cantidadEnVenta(venta, lote);
        }
        lote = lote->sig;
    }

    return total;
}

// agrega un medicamento a la venta: devuelve 1 si se pudo y 0 si no
int agregarMedicamento(Venta *venta, Medicamento *medicamento, int cantidad){

    //1. Revisar que se pueda vender
    if(medicamento->estado == 0){
        printf("El medicamento esta inactivo\n");
        return 0;
    }

    if(cantidad <= 0){
        printf("La cantidad debe ser mayor a 0\n");
        return 0;
    }

    int disponible = stockDisponible(venta, medicamento);

    if(cantidad > disponible){
        printf("Stock insuficiente, disponible: %d\n", disponible);
        return 0;
    }

    //2. Tomar de los lotes en orden (primero el que caduca antes)
    Lote *lote = medicamento->lotes;

    while(lote != NULL && cantidad > 0){

        int libre = lote->cantidad - cantidadEnVenta(venta, lote);

        if(fechaANumero(lote->caducidad) >= fechaANumero(venta->fecha) && libre > 0){

            // del lote sale lo que falta, o todo lo que le queda
            int tomar = cantidad;

            if(tomar > libre){
                tomar = libre;
            }

            DetalleVenta *nuevo = crearDetalle(medicamento, lote, tomar);

            if(nuevo == NULL){
                return 0;
            }

            agregarDetalle(venta, nuevo);
            cantidad = cantidad - tomar;
        }

        lote = lote->sig;
    }

    return 1;
}

// aqui recien se descuenta el stock
void confirmarVenta(ListaVentas *ventas, Venta *venta){

    //1. Descontar cada detalle de su lote
    DetalleVenta *actual = venta->detalles;

    while(actual != NULL){
        actual->lote->cantidad = actual->lote->cantidad - actual->cantidad;
        actual = actual->sig;
    }

    //2. Guardar la venta en la lista
    agregarVenta(ventas, venta);
}

// libera una venta cancelada, el stock no se toco
void liberarVenta(Venta *venta){

    DetalleVenta *actual = venta->detalles;

    while(actual != NULL){
        DetalleVenta *siguiente = actual->sig;
        free(actual);
        actual = siguiente;
    }

    free(venta);
}
