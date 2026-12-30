#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/reservas.h"
#include "../include/utils.h"
#include "../include/medicamentos.h"
#include "../include/ventas.h"

// crea una reserva vacia
Reserva *crearReserva(int codigo, char fecha[]){

    Reserva *nueva = malloc(sizeof(Reserva));

    if(nueva == NULL){
        printf("Error al asignar memoria\n");
        return NULL;
    }

    nueva->codigo = codigo;
    strcpy(nueva->fecha, fecha);
    nueva->detalles = NULL;
    nueva->sig = NULL;

    return nueva;
}

// agrega la reserva al final de la lista del cliente
void agregarReserva(Cliente *cliente, Reserva *nueva){

    //1. Si es la primera reserva
    if(cliente->reservas == NULL){
        cliente->reservas = nueva;
    }
    //2. Si no, avanzar hasta la ultima
    else{
        Reserva *actual = cliente->reservas;

        while(actual->sig != NULL){
            actual = actual->sig;
        }
        actual->sig = nueva;
    }
}

// busca si el medicamento ya esta en la reserva
DetalleReserva *buscarDetalleReserva(Reserva *reserva, Medicamento *medicamento){

    DetalleReserva *actual = reserva->detalles;

    while(actual != NULL){
        if(actual->medicamento == medicamento){
            return actual;
        }
        actual = actual->sig;
    }

    return NULL;
}

// agrega el medicamento, si ya estaba solo suma la cantidad
void agregarDetalleReserva(Reserva *reserva, Medicamento *medicamento, int cantidad){

    DetalleReserva *existe = buscarDetalleReserva(reserva, medicamento);

    if(existe != NULL){
        existe->cantidad = existe->cantidad + cantidad;
        return;
    }

    DetalleReserva *nuevo = malloc(sizeof(DetalleReserva));

    if(nuevo == NULL){
        printf("Error al asignar memoria\n");
        return;
    }

    nuevo->medicamento = medicamento;
    nuevo->cantidad = cantidad;
    nuevo->sig = NULL;

    // va al final, como en los detalles de venta
    if(reserva->detalles == NULL){
        reserva->detalles = nuevo;
    }else{
        DetalleReserva *actual = reserva->detalles;

        while(actual->sig != NULL){
            actual = actual->sig;
        }
        actual->sig = nuevo;
    }
}

// unidades de los lotes que no han caducado en esa fecha
int stockVigente(Lote *lista, char fecha[]){

    int total = 0;
    Lote *actual = lista;

    while(actual != NULL){
        if(fechaANumero(actual->caducidad) >= fechaANumero(fecha)){
            total = total + actual->cantidad;
        }
        actual = actual->sig;
    }

    return total;
}

// pide los datos y guarda la reserva: devuelve 1 si se guardo y 0 si no
int registrarReserva(Cliente *cliente, Medicamento *raiz, int codigo){

    char fecha[11];
    char codigoMedicamento[10];
    int cantidad;

    printf("Fecha de la reserva (dd/mm/aaaa): ");
    leerFecha(fecha);

    Reserva *reserva = crearReserva(codigo, fecha);

    if(reserva == NULL){
        return 0;
    }

    //1. Agregar medicamentos hasta que escriba 0
    do{
        printf("\nCodigo del medicamento (0 para terminar): ");
        scanf(" %9s", codigoMedicamento);

        if(strcmp(codigoMedicamento, "0") != 0){

            Medicamento *medicamento = buscarMedicamento(raiz, codigoMedicamento);

            if(medicamento == NULL){
                printf("Medicamento no encontrado\n");
            }else if(medicamento->estado == 0){
                printf("El medicamento esta inactivo\n");
            }else{
                int disponible = stockVigente(medicamento->lotes, fecha);
                DetalleReserva *existe = buscarDetalleReserva(reserva, medicamento);

                // restar lo que ya esta anotado en esta reserva
                if(existe != NULL){
                    disponible = disponible - existe->cantidad;
                }

                printf("%s  |  Disponible: %d\n", medicamento->nombre, disponible);
                printf("Cantidad: ");

                if(scanf(" %d", &cantidad) != 1){
                    scanf("%*[^\n]");
                    cantidad = 0;
                }

                if(cantidad <= 0){
                    printf("La cantidad debe ser mayor a 0\n");
                }else if(cantidad > disponible){
                    printf("Stock insuficiente\n");
                }else{
                    agregarDetalleReserva(reserva, medicamento, cantidad);
                    printf("Agregado\n");
                }
            }
        }
    }while(strcmp(codigoMedicamento, "0") != 0);

    //2. Si no agrego nada, no hay reserva
    if(reserva->detalles == NULL){
        printf("\nNo se registro ninguna reserva\n");
        free(reserva);
        return 0;
    }

    //3. Guardarla en la lista del cliente
    agregarReserva(cliente, reserva);
    printf("\nReserva numero %d registrada.\n", reserva->codigo);

    return 1;
}

// MOSTRAR Y CANCELAR

// muestra las reservas del cliente
void mostrarReservas(Cliente *cliente){

    if(cliente->reservas == NULL){
        printf("El cliente no tiene reservas\n");
        return;
    }

    printf("\nReservas de: %s\n\n", cliente->nombre);
    printf("%-7s %-11s %-25s %s\n", "Codigo", "Fecha", "Medicamento", "Cant.");
    printf("----------------------------------------------------\n");

    Reserva *actual = cliente->reservas;

    while(actual != NULL){
        DetalleReserva *detalle = actual->detalles;

        while(detalle != NULL){
            // el codigo y la fecha solo van en la primera fila
            if(detalle == actual->detalles){
                printf("%-7d %-11s ", actual->codigo, actual->fecha);
            }else{
                printf("%-7s %-11s ", "", "");
            }

            printf("%-25.25s %d\n", detalle->medicamento->nombre, detalle->cantidad);
            detalle = detalle->sig;
        }

        printf("----------------------------------------------------\n");
        actual = actual->sig;
    }
}

// libera la reserva y su lista de medicamentos
void liberarReserva(Reserva *reserva){

    DetalleReserva *actual = reserva->detalles;

    while(actual != NULL){
        DetalleReserva *siguiente = actual->sig;
        free(actual);
        actual = siguiente;
    }

    free(reserva);
}

// saca la reserva de la lista: devuelve 1 si se pudo y 0 si no existe
int cancelarReserva(Cliente *cliente, int codigo){

    Reserva *actual = cliente->reservas;
    Reserva *anterior = NULL;

    //1. Buscar la reserva, recordando la de atras
    while(actual != NULL && actual->codigo != codigo){
        anterior = actual;
        actual = actual->sig;
    }

    if(actual == NULL){
        return 0;
    }

    //2. Sacarla de la lista
    if(anterior == NULL){
        cliente->reservas = actual->sig;    // era la primera
    }else{
        anterior->sig = actual->sig;        // se salta la cancelada
    }

    //3. Liberar su memoria
    liberarReserva(actual);

    return 1;
}

// busca una reserva del cliente por su codigo
Reserva *buscarReserva(Cliente *cliente, int codigo){

    Reserva *actual = cliente->reservas;

    while(actual != NULL){
        if(actual->codigo == codigo){
            return actual;
        }
        actual = actual->sig;
    }

    return NULL;
}

// convierte la reserva en venta, revisando el stock otra vez
void concretarReserva(ListaVentas *ventas, Cliente *cliente, int codigo){

    char fecha[11];
    int respuesta;

    Reserva *reserva = buscarReserva(cliente, codigo);

    if(reserva == NULL){
        printf("Reserva no encontrada\n");
        return;
    }

    printf("Fecha de la venta (dd/mm/aaaa): ");
    leerFecha(fecha);

    Venta *venta = crearVenta(fecha, cliente);

    if(venta == NULL){
        return;
    }

    //1. Pasar cada medicamento de la reserva a la venta
    DetalleReserva *actual = reserva->detalles;

    while(actual != NULL){
        if(agregarMedicamento(venta, actual->medicamento, actual->cantidad) == 0){
            printf("No se pudo concretar por: %s\n", actual->medicamento->nombre);
            liberarVenta(venta);
            return;     // la reserva se queda guardada
        }
        actual = actual->sig;
    }

    //2. Mostrar y confirmar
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
        confirmarVenta(ventas, venta);          // descuenta stock y apila
        cancelarReserva(cliente, codigo);       // la reserva ya se cumplio
        printf("\nReserva concretada, venta numero %d\n", venta->num);
    }else{
        liberarVenta(venta);
        printf("\nVenta cancelada, la reserva sigue guardada\n");
    }
}

// si algun cliente del arbol tiene el medicamento reservado
int medicamentoEnReservas(Cliente *raiz, Medicamento *medicamento){

    // no hay mas clientes por este lado
    if(raiz == NULL){
        return 0;
    }

    //1. Revisar las reservas de este cliente
    Reserva *actual = raiz->reservas;

    while(actual != NULL){
        if(buscarDetalleReserva(actual, medicamento) != NULL){
            return 1;
        }
        actual = actual->sig;
    }

    //2. Buscar en el hijo izquierdo y luego en el derecho
    if(medicamentoEnReservas(raiz->izq, medicamento) == 1){
        return 1;
    }

    return medicamentoEnReservas(raiz->der, medicamento);
}


// libera todas las reservas del cliente
void liberarReservasCliente(Cliente *cliente){
    Reserva *actual = cliente->reservas;

    while(actual != NULL){
        Reserva *siguiente = actual->sig;
        liberarReserva(actual);
        actual = siguiente;
    }

    cliente->reservas = NULL;
}
