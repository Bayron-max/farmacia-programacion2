#include <stdio.h>

#include "../include/utils.h"
#include "../include/menus.h"
#include "../include/datos.h"
#include "../include/ventas.h"

#include "../include/clientes.h"
#include "../include/medicamentos.h"
#include "../include/cola_atencion.h"
#include "../include/proveedores.h"
#include "../include/historial.h"
#include "../include/reservas.h"
#include "../include/lotes.h"

int main(){

    // los datos viven aqui y se pasan a los submenus
    Cliente *raiz = NULL;
    Medicamento *raizMedicamento = NULL;
    ColaAtencion cola = {0, NULL, NULL};
    Proveedor *listaProveedores = NULL;
    ListaVentas ventas = {0, NULL, NULL}; 

    int numReserva = 0;     // contador de reservas
    
    int opcion;

    // cargar los datos al iniciar
    listaProveedores = cargarProveedores(listaProveedores);
    raizMedicamento = cargarMedicamentos(raizMedicamento);
    cargarLotes(raizMedicamento, listaProveedores);
    raiz = cargarClientes(raiz);

    do{
        printf("FarmaU\n");
        printf("1. Clientes\n");
        printf("2. Medicamentos\n");
        printf("3. Atencion al cliente\n");
        printf("4. Ventas y reservas\n");
        printf("5. Reportes\n");
        printf("6. Proveedores\n");
        printf("0. Salir\n");
        printf("Ingrese la opcion: ");

        if(scanf(" %d", &opcion) != 1){
            scanf("%*[^\n]");
            opcion = -1;
        }

        clean();

        switch(opcion){
            case 1:
                raiz = menuClientes(raiz, &cola, &ventas);
            break;

            case 2:
                raizMedicamento = menuMedicamentos(raizMedicamento, listaProveedores, raiz, &ventas);
            break;

            case 3:
                menuAtencion(&cola, raiz, &ventas, raizMedicamento);
            break;

            case 4:
                //ANTES: consultarVenta(&ventas);
                numReserva = menuVentas(raiz, raizMedicamento, &ventas, numReserva);
            break;

            case 5:
                menuReportes(raizMedicamento, &ventas);
            break;

            case 6:
                listaProveedores = menuProveedores(listaProveedores);
            break;

            case 0:
                printf("Gracias por preferirnos.\n");
            break;

            default:
                printf("Opcion no valida, intente otra vez.\n\n");
            break;
        }
    }while(opcion != 0);

    // liberar memoria
    liberarCola(&cola);
    liberarArbolClientes(raiz);
    liberarVentas(&ventas);
    liberarArbolMedicamentos(raizMedicamento);
    liberarProveedores(listaProveedores);
    
    return 0;
}