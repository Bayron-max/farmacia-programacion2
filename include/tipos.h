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

    //HISORIAL
    struct NodoHistorial *historial;   // tope de la pila de compras

    //RESERVA
    struct Reserva *reservas;      // inicio de su lista de reservas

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

// Proveedor: nodo de la lista simple de proveedores
//listaProveedores -> [RUC | nombre] -> [RUC | nombre] -> NULL
typedef struct Proveedor{
    char ruc[14];           // 13 digitos, identificador unico
    char nombre[100];       // nombre o razon social
    char telefono[11];
    char correo[60];

    struct Proveedor *sig;  // siguiente proveedor

}Proveedor;

// Lote: nodo de la lista de cada medicamento
// medicamento->lotes -> [vence primero] -> [vence despues] -> NULL
typedef struct Lote{
    char codigo[10];
    char caducidad[11];     // dd/mm/aaaa
    int cantidad;           // unidades disponibles

    Proveedor *proveedor;   // apunta al proveedor, no es una copia

    struct Lote *sig;

}Lote;

/*================================================================================*/

// Venta: nodo de la lista de ventas
typedef struct Venta{
    int num;
    char fecha[11];
    float total;

    Cliente *cliente;           // quien compro, no es una copia
    struct DetalleVenta *detalles;     // inicio de su lista de detalles

    struct Venta *sig;

}Venta;

// DetalleVenta: cada linea de una venta
// si la cantidad sale de dos lotes, se crean dos detalles
typedef struct DetalleVenta{
    Medicamento *medicamento;   // apunta al nodo del ABB
    Lote *lote;                 // de que lote salio
    int cantidad;
    float precioUnitario;       // precio al momento de vender

    struct DetalleVenta *sig;

}DetalleVenta;

// ListaVentas: igual que ColaAtencion, guarda contador, inicio y fin
typedef struct ListaVentas{
    int numVenta;               // contador de ventas

    Venta *inicio;
    Venta *fin;

}ListaVentas;

/*================================================================================*/

// Historial: pila de compras de cada cliente
// cliente->historial -> [Venta 3] -> [Venta 1] -> NULL
typedef struct NodoHistorial{
    struct Venta *venta;            // apunta a la venta, no es una copia

    struct NodoHistorial *sig;      // compra anterior

}NodoHistorial;

/*================================================================================*/

/*
cliente->reservas -> [1 | 30/12/2026] -> [2 | 02/01/2027] -> NULL
                            |
                            v
                      [Paracetamol x2] -> [Ibuprofeno x1] -> NULL
*/

// Reserva: nodo de la lista de cada cliente
// cliente->reservas -> [1] -> [2] -> NULL
typedef struct Reserva{
    int codigo;                     // lo pone el programa
    char fecha[11];

    struct DetalleReserva *detalles;    // inicio de su lista de medicamentos

    struct Reserva *sig;

}Reserva;

// DetalleReserva: cada medicamento de una reserva
typedef struct DetalleReserva{
    Medicamento *medicamento;       // apunta al nodo del ABB
    int cantidad;

    struct DetalleReserva *sig;

}DetalleReserva;

/*================================================================================*/


#endif