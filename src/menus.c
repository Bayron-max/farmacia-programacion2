#include <stdio.h>

#include "../include/menus.h"
#include "../include/utils.h"
#include "../include/clientes.h"
#include "../include/cola_atencion.h"
#include "../include/medicamentos.h"
#include "../include/proveedores.h"
#include "../include/lotes.h"
#include "../include/ventas.h"
#include "../include/historial.h"
#include "../include/reservas.h"
#include "../include/reportes.h"

// Submenu de clientes
/*ANTES: Cliente *menuClientes(Cliente *raiz, ColaAtencion *cola);*/
Cliente *menuClientes(Cliente *raiz, ColaAtencion *cola, ListaVentas *ventas){

    int opcion;

    //case: 3 y 5
    char cedula[11];
    Cliente *encontrado;

    do{
        printf("Clientes\n");
        printf("1. Registrar\n");
        printf("2. Mostrar\n");
        printf("3. Buscar\n");
        printf("4. Modificar\n");
        printf("5. Eliminar\n");

        printf("6. Historial de compras\n");

        printf("0. Volver\n");
        printf("Ingrese la opcion: ");

        if(scanf(" %d", &opcion) != 1){
            scanf("%*[^\n]");
            opcion = -1;
        }

        clean();

        switch(opcion){

            // Registrar cliente
            case 1:
                printf("Registrar\n");
                raiz = registrarCliente(raiz);
            break;

            // Mostrar clientes
            case 2:
                if(raiz == NULL){
                    printf("No hay clientes\n");
                }else{
                    printf("%-12s %-30s %-12s %s\n", "Cedula", "Nombre", "Telefono", "Estado");
                    printf("----------------------------------------------------------------\n");
                    mostrarClientes(raiz);
                }
                pausa();
                clean();
            break;

            // Buscar clientes
            case 3:
                printf("Buscar\n");
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);

                encontrado = buscarCliente(raiz, cedula);

                if(encontrado == NULL){
                    printf("\nCliente no encontrado\n");
                }else{
                    printf("\nDatos\n");
                    printf("Cedula: %s\n", encontrado->cedula);
                    printf("Nombre: %s\n", encontrado->nombre);
                    printf("Direccion: %s\n", encontrado->direccion);
                    printf("Telefono: %s\n", encontrado->telefono);
                    printf("Correo: %s\n", encontrado->correo);

                    if(encontrado->estado == 1){
                        printf("Estado: Activo\n");
                    }else{
                        printf("Estado: Inactivo\n");
                    }
                }

                pausa();
                clean();
            break;

            // Modificar clientes
            case 4:
                printf("Modificar\n");
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);
                modificarCliente(raiz, cedula);
                clean();
            break;

            // Eliminar clientes
            case 5:
                printf("Eliminar\n");
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);

                //1. Busca al cliente
                encontrado = buscarCliente(raiz, cedula);

                if(encontrado == NULL){
                    printf("Cliente no encontrado\n");
                    pausa();
                    clean();
                }
                //2. No se elimina si esta esperando en la cola
                else if(estaEnCola(cola, encontrado) == 1){
                    printf("No se puede eliminar, esta en la cola de atencion\n");
                    pausa();
                    clean();
                }
                //3. Si tiene compras no se borra, queda inactivo
                else if(tieneCompras(ventas, encontrado) == 1 || encontrado->reservas != NULL){
                    encontrado->estado = 0;
                    printf("Tiene compras o reservas, queda Inactivo\n");
                    pausa();
                    clean();
                }
                //4. Si no, se elimina del ABB
                else{
                    raiz = eliminarCliente(raiz, cedula);
                    clean();
                    printf("Eliminado correctamente.\n\n");
                }
            break;

            // Historial de compras
            case 6:
                printf("Historial\n");
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);

                encontrado = buscarCliente(raiz, cedula);

                if(encontrado == NULL){
                    printf("\nCliente no encontrado\n");
                }else{
                    mostrarHistorial(encontrado);
                }

                pausa();
                clean();
            break;

            case 0:
            break;

            default:
                printf("Opcion no valida, intente otra vez.\n\n");
            break;
        }
    }while(opcion != 0);

    return raiz;
}

// Submenu de medicamentos
Medicamento *menuMedicamentos(Medicamento *raiz, Proveedor *listaProveedores, Cliente *raizCliente, ListaVentas *ventas){

    int opcion;

    //case: 3, 5, 6 y 7
    char codigo[10];
    Medicamento *encontrado;

    do{
        printf("Medicamentos\n");
        printf("1. Registrar\n");
        printf("2. Mostrar\n");
        printf("3. Buscar\n");
        printf("4. Modificar\n");
        printf("5. Eliminar\n");
        printf("6. Registrar lote\n");
        printf("7. Ver lotes\n");
        printf("0. Volver\n");
        printf("Ingrese la opcion: ");

        if(scanf(" %d", &opcion) != 1){
            scanf("%*[^\n]");
            opcion = -1;
        }

        clean();

        switch(opcion){

            // Registrar medicamento
            case 1:
                printf("Registrar\n");
                raiz = registrarMedicamento(raiz);
            break;

            // Mostrar medicamentos
            case 2:
            
                if(raiz == NULL){
                    printf("No hay medicamentos\n");
                }else{
                    printf("%-8s %-25s %-8s %-7s %s\n", "Codigo", "Nombre", "Precio", "Stock", "Estado");
                    printf("----------------------------------------------------------------\n");
                    mostrarMedicamentos(raiz);
                }
                pausa();
                clean();
            break;

            // Buscar medicamento
            case 3:
                printf("Buscar\n");
                printf("Ingrese el codigo: ");
                scanf(" %9s", codigo);

                encontrado = buscarMedicamento(raiz, codigo);

                if(encontrado == NULL){
                    printf("\nMedicamento no encontrado\n");
                }else{
                    mostrarDatosMedicamento(encontrado);
                    printf("Stock: %d\n", calcularStock(encontrado->lotes));
                }

                pausa();
                clean();
            break;

            // Modificar medicamento
            case 4:
                printf("Modificar\n");
                printf("Ingrese el codigo: ");
                scanf(" %9s", codigo);
                modificarMedicamento(raiz, codigo);
                clean();
            break;

            // Eliminar medicamento
            case 5:
                printf("Eliminar\n");
                printf("Ingrese el codigo: ");
                scanf(" %9s", codigo);

                //1. Busca el medicamento
                encontrado = buscarMedicamento(raiz, codigo);

                if(encontrado == NULL){
                    printf("Medicamento no encontrado\n");
                    pausa();
                    clean();
                }
                //2. Con stock, ventas o reservas no se borra, queda inactivo
                else if(calcularStock(encontrado->lotes) > 0 || medicamentoEnVentas(ventas, encontrado) == 1 || medicamentoEnReservas(raizCliente, encontrado) == 1){
                    encontrado->estado = 0;
                    printf("Tiene stock, ventas o reservas, queda Inactivo\n");
                    pausa();
                    clean();
                }
                //3. Si no, se elimina del ABB
                else{
                    liberarLotes(encontrado->lotes);    // libera los lotes vacios
                    encontrado->lotes = NULL;
                    raiz = eliminarMedicamento(raiz, codigo);
                    clean();
                    printf("Eliminado correctamente.\n\n");
                }
            break;

            // Registrar lote
            case 6:
                printf("Registrar lote\n");
                printf("Ingrese el codigo del medicamento: ");
                scanf(" %9s", codigo);
                registrarLote(raiz, codigo, listaProveedores);
            break;

            // Ver lotes de un medicamento
            case 7:
                printf("Lotes\n");
                printf("Ingrese el codigo del medicamento: ");
                scanf(" %9s", codigo);

                encontrado = buscarMedicamento(raiz, codigo);

                if(encontrado == NULL){
                    printf("Medicamento no encontrado\n");
                }else{
                    printf("Medicamento: %s  |  Stock: %d\n", encontrado->nombre, calcularStock(encontrado->lotes));
                    mostrarLotes(encontrado->lotes);
                }

                pausa();
                clean();
            break;

            case 0:
            break;

            default:
                printf("Opcion no valida, intente otra vez.\n\n");
            break;
        }
    }while(opcion != 0);

    return raiz;
}

// Submenu de atencion
/*ANTES: void menuAtencion(ColaAtencion *cola, Cliente *raiz) */
void menuAtencion(ColaAtencion *cola, Cliente *raiz, ListaVentas *ventas, Medicamento *raizMedicamento){

    int opcion;

    //case: 1
    char cedula[11];
    Cliente *encontrado;
    char fecha[11];

    //case: 3
    int respuesta;

    do{
        printf("Atencion al cliente\n");
        printf("1. Encolar\n");
        printf("2. Mostrar cola\n");
        printf("3. Ver siguiente y Atender\n");
        printf("0. Volver\n");
        printf("Ingrese la opcion: ");

        if(scanf(" %d", &opcion) != 1){
            scanf("%*[^\n]");
            opcion = -1;
        }

        clean();

        switch(opcion){

            // Encolar
            case 1:
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);
                encontrado = buscarCliente(raiz, cedula);

                if(encontrado == NULL){
                    printf("Cliente no encontrado\n");
                    pausa();
                    clean();
                }else{
                    printf("Ingrese la fecha (dd/mm/aaaa): ");
                    leerFecha(fecha);
                    encolar(cola, encontrado, fecha);
                    clean();
                    printf("Agregado correctamente.\n\n");
                }
            break;

            // Mostrar cola
            case 2:
                mostrarCola(cola);
                pausa();
                clean();
            break;

            // Ver siguiente y atender (descolar)
            case 3:
                verSiguiente(cola);

                if(cola->inicio != NULL){

                    // repite hasta que ingrese 0, 1 o 2
                    do{
                        printf("\n1. Vender\n");
                        printf("2. Atender sin compra\n");
                        printf("0. Dejar en la fila\n");
                        printf("Ingrese la opcion: ");

                        if(scanf(" %d", &respuesta) != 1){
                            scanf("%*[^\n]");
                            respuesta = -1;
                        }
                    }while(respuesta < 0 || respuesta > 2);

                    if(respuesta == 1){
                        // la venta usa el cliente y la fecha del turno
                        registrarVenta(ventas, raizMedicamento, cola->inicio->cliente, cola->inicio->fecha);
                        atender(cola);
                    }else if(respuesta == 2){
                        atender(cola);
                        printf("Turno atendido sin compra.\n");
                    }
                }

                pausa();
                clean();
            break;

            case 0:
            break;

            default:
                printf("Opcion no valida, intente otra vez.\n\n");
            break;
        }
    }while(opcion != 0);
}

// Submenu de proveedores
Proveedor *menuProveedores(Proveedor *lista){

    int opcion;

    //case: 3
    char ruc[14];
    Proveedor *encontrado;

    do{
        printf("Proveedores\n");
        printf("1. Registrar\n");
        printf("2. Mostrar\n");
        printf("3. Buscar\n");
        printf("0. Volver\n");
        printf("Ingrese la opcion: ");

        if(scanf(" %d", &opcion) != 1){
            scanf("%*[^\n]");
            opcion = -1;
        }

        clean();

        switch(opcion){

            // Registrar proveedor
            case 1:
                printf("Registrar\n");
                lista = registrarProveedor(lista);
            break;

            // Mostrar proveedores
            case 2:
                mostrarProveedores(lista);
                pausa();
                clean();
            break;

            // Buscar proveedor
            case 3:
                printf("Buscar\n");
                printf("Ingrese el RUC: ");
                scanf(" %13s", ruc);

                encontrado = buscarProveedor(lista, ruc);

                if(encontrado == NULL){
                    printf("\nProveedor no encontrado\n");
                }else{
                    printf("\nDatos\n");
                    printf("RUC: %s\n", encontrado->ruc);
                    printf("Nombre: %s\n", encontrado->nombre);
                    printf("Telefono: %s\n", encontrado->telefono);
                    printf("Correo: %s\n", encontrado->correo);
                }

                pausa();
                clean();
            break;

            case 0:
            break;

            default:
                printf("Opcion no valida, intente otra vez.\n\n");
            break;
        }
    }while(opcion != 0);

    return lista;
}

// Submenu de ventas y reservas, devuelve el contador de reservas
int menuVentas(Cliente *raiz, Medicamento *raizMedicamento, ListaVentas *ventas, int numReserva){

    int opcion;

    //case: 2
    char cedula[11];
    Cliente *encontrado;

    //case: 4
    int codigo;

    do{
        printf("Ventas y reservas\n");
        printf("1. Consultar venta\n");
        printf("2. Registrar reserva\n");
        printf("3. Mostrar reservas\n");
        printf("4. Cancelar reserva\n");
        printf("5. Concretar reserva\n");
        printf("0. Volver\n");
        printf("Ingrese la opcion: ");

        if(scanf(" %d", &opcion) != 1){
            scanf("%*[^\n]");
            opcion = -1;
        }

        clean();

        switch(opcion){

            // Consultar venta
            case 1:
                consultarVenta(ventas);
                pausa();
                clean();
            break;

            // Registrar reserva
            case 2:
                printf("Registrar reserva\n");
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);

                encontrado = buscarCliente(raiz, cedula);

                if(encontrado == NULL){
                    printf("\nCliente no encontrado\n");
                }else if(registrarReserva(encontrado, raizMedicamento, numReserva + 1) == 1){
                    numReserva = numReserva + 1;
                }

                pausa();
                clean();
            break;

            // Mostrar reservas
            case 3:
                printf("Mostrar reservas\n");
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);

                encontrado = buscarCliente(raiz, cedula);

                if(encontrado == NULL){
                    printf("\nCliente no encontrado\n");
                }else{
                    mostrarReservas(encontrado);
                }

                pausa();
                clean();
            break;

            // Cancelar reserva
            case 4:
                printf("Cancelar reserva\n");
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);

                encontrado = buscarCliente(raiz, cedula);

                if(encontrado == NULL){
                    printf("\nCliente no encontrado\n");
                }else if(encontrado->reservas == NULL){
                    printf("El cliente no tiene reservas\n");
                }else{
                    // primero se muestran para saber el codigo
                    mostrarReservas(encontrado);

                    printf("\nCodigo a cancelar (0 para salir): ");

                    if(scanf(" %d", &codigo) != 1){
                        scanf("%*[^\n]");
                        codigo = 0;
                    }

                    if(codigo != 0){
                        if(cancelarReserva(encontrado, codigo) == 1){
                            printf("Reserva cancelada\n");
                        }else{
                            printf("Reserva no encontrada\n");
                        }
                    }
                }

                pausa();
                clean();
            break;

            // Concretar reserva
            case 5:
                printf("Concretar reserva\n");
                printf("Ingrese la cedula: ");
                scanf(" %10s", cedula);

                encontrado = buscarCliente(raiz, cedula);

                if(encontrado == NULL){
                    printf("\nCliente no encontrado\n");
                }else if(encontrado->reservas == NULL){
                    printf("El cliente no tiene reservas\n");
                }else{
                    mostrarReservas(encontrado);

                    printf("\nCodigo a concretar (0 para salir): ");

                    if(scanf(" %d", &codigo) != 1){
                        scanf("%*[^\n]");
                        codigo = 0;
                    }

                    if(codigo != 0){
                        concretarReserva(ventas, encontrado, codigo);
                    }
                }

                pausa();
                clean();
            break;

            case 0:
            break;

            default:
                printf("Opcion no valida, intente otra vez.\n\n");
            break;
        }
    }while(opcion != 0);

    return numReserva;
}

// Submenu de reportes
void menuReportes(Medicamento *raizMedicamento, ListaVentas *ventas){

    int opcion;

    //case: 1 y 2
    char hoy[11];

    //case: 3
    char desde[11];
    char hasta[11];

    do{
        printf("Reportes\n");
        printf("1. Stock bajo\n");
        printf("2. Lotes caducados y por caducar\n");
        printf("3. Generar reportes .txt\n");
        printf("0. Volver\n");
        printf("Ingrese la opcion: ");

        if(scanf(" %d", &opcion) != 1){
            scanf("%*[^\n]");
            opcion = -1;
        }

        clean();

        switch(opcion){

            // Stock bajo
            case 1:
                printf("Fecha de hoy (dd/mm/aaaa): ");
                leerFecha(hoy);
                mostrarStockBajo(stdout, raizMedicamento, hoy);
                pausa();
                clean();
            break;

            // Caducados y por caducar
            case 2:
                printf("Fecha de hoy (dd/mm/aaaa): ");
                leerFecha(hoy);
                mostrarCaducidad(stdout, raizMedicamento, hoy);
                pausa();
                clean();
            break;
            
            // Generar los 4 archivos
            case 3:
                printf("Fecha de hoy (dd/mm/aaaa): ");
                leerFecha(hoy);

                printf("Ingresos desde (dd/mm/aaaa): ");
                leerFecha(desde);

                printf("Ingresos hasta (dd/mm/aaaa): ");
                leerFecha(hasta);

                // la fecha final no puede ser anterior a la inicial
                while(fechaADias(hasta) < fechaADias(desde)){
                    printf("Debe ser %s o posterior: ", desde);
                    leerFecha(hasta);
                }

                generarReportes(raizMedicamento, ventas, hoy, desde, hasta);
                pausa();
                clean();
            break;

            case 0:
            break;

            default:
                printf("Opcion no valida, intente otra vez.\n\n");
            break;
        }
    }while(opcion != 0);
}



