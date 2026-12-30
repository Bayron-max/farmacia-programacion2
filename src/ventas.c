#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/ventas.h"
#include "../include/utils.h"
#include "../include/medicamentos.h"
#include "../include/historial.h"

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

    //HISTORIAL
    //3. Apilar en el historial del cliente
    apilarHistorial(venta->cliente, venta);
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

// muestra las lineas de una venta y el total
void mostrarDetalles(Venta *venta){

    printf("%-25s %-8s %-8s %-10s %s\n", "Medicamento", "Lote", "Cant.", "Precio", "Subtotal");
    printf("---------------------------------------------------------------\n");

    DetalleVenta *actual = venta->detalles;

    while(actual != NULL){
        float subtotal = actual->cantidad * actual->precioUnitario;

        printf("%-25.25s %-8s %-8d %-10.2f %.2f\n", actual->medicamento->nombre, actual->lote->codigo, actual->cantidad, actual->precioUnitario, subtotal);
        actual = actual->sig;
    }

    printf("---------------------------------------------------------------\n");
    printf("%-54s %.2f\n", "TOTAL", venta->total);
}

// pide los medicamentos y confirma o cancela la venta
void registrarVenta(ListaVentas *ventas, Medicamento *raiz, Cliente *cliente, char fecha[]){

    char codigo[10];
    int cantidad;
    int respuesta;

    Venta *venta = crearVenta(fecha, cliente);

    if(venta == NULL){
        return;
    }

    //1. Agregar medicamentos hasta que escriba 0
    do{
        printf("\nCodigo del medicamento (0 para terminar): ");
        scanf(" %9s", codigo);

        if(strcmp(codigo, "0") != 0){

            Medicamento *medicamento = buscarMedicamento(raiz, codigo);

            if(medicamento == NULL){
                printf("Medicamento no encontrado\n");
            }else{
                printf("%s  |  Precio: %.2f  |  Disponible: %d\n", medicamento->nombre, medicamento->precio, stockDisponible(venta, medicamento));
                printf("Cantidad: ");

                if(scanf(" %d", &cantidad) != 1){
                    scanf("%*[^\n]");
                    cantidad = 0;
                }

                if(agregarMedicamento(venta, medicamento, cantidad) == 1){
                    printf("Agregado, total parcial: %.2f\n", venta->total);
                }
            }
        }
    }while(strcmp(codigo, "0") != 0);

    //2. Si no agrego nada, no hay venta
    if(venta->detalles == NULL){
        printf("\nNo se registro ninguna venta\n");
        liberarVenta(venta);
        return;
    }

    //3. Mostrar el detalle y confirmar
    printf("\n");
    mostrarDetalles(venta);

    do{
        printf("Confirmar venta? 1.Si | 0.No: ");

        if(scanf(" %d", &respuesta) != 1){
            scanf("%*[^\n]");
            respuesta = -1;
        }
    }while(respuesta != 0 && respuesta != 1);

    if(respuesta == 1){
        confirmarVenta(ventas, venta);      // aqui se descuenta el stock
        printf("\nVenta numero %d registrada.\n", venta->num);
    }else{
        liberarVenta(venta);
        printf("\nVenta cancelada\n");
    }
}

// pide el numero, busca la venta y la muestra
void consultarVenta(ListaVentas *ventas){

    int num;

    printf("Numero de venta: ");

    if(scanf(" %d", &num) != 1){
        scanf("%*[^\n]");
        num = 0;
    }

    // recorrer la lista
    Venta *actual = ventas->inicio;

    while(actual != NULL && actual->num != num){
        actual = actual->sig;
    }

    if(actual == NULL){
        printf("Venta no encontrada\n");
        return;
    }

    printf("\nVenta:   %d\n", actual->num);
    printf("Fecha:   %s\n", actual->fecha);
    printf("Cliente: %s - %s\n\n", actual->cliente->cedula, actual->cliente->nombre);
    mostrarDetalles(actual);
}

// 1 si el cliente tiene alguna venta, 0 si no
int tieneCompras(ListaVentas *ventas, Cliente *cliente){

    Venta *actual = ventas->inicio;

    while(actual != NULL){
        if(actual->cliente == cliente){
            return 1;
        }
        actual = actual->sig;
    }

    return 0;
}


//Reglas de eliminar
//Un medicamento solo se borra si no tiene stock, ventas ni reservas.

// si el medicamento aparece en alguna venta, 0 si no
int medicamentoEnVentas(ListaVentas *ventas, Medicamento *medicamento){

    Venta *venta = ventas->inicio;

    while(venta != NULL){
        DetalleVenta *detalle = venta->detalles;

        while(detalle != NULL){
            if(detalle->medicamento == medicamento){
                return 1;
            }
            detalle = detalle->sig;
        }
        venta = venta->sig;
    }

    return 0;
}

// libera todas las ventas
void liberarVentas(ListaVentas *ventas){

    Venta *actual = ventas->inicio;

    while(actual != NULL){
        Venta *siguiente = actual->sig;
        liberarVenta(actual);
        actual = siguiente;
    }

    ventas->inicio = NULL;
    ventas->fin = NULL;

}

