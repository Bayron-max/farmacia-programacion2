#include <stdio.h>

#include "../include/utils.h"
#include "../include/menus.h"

int main(){

    // los datos viven aqui y se pasan a los submenus
    Cliente *raiz = NULL;
    Medicamento *raizMedicamento = NULL;
    ColaAtencion cola = {0, NULL, NULL};

    int opcion;

    do{
        printf("FarmaU\n");
        printf("1. Clientes\n");
        printf("2. Medicamentos\n");
        printf("3. Atencion al cliente\n");
        printf("4. Ventas y reservas\n");
        printf("5. Reportes\n");
        printf("0. Salir\n");
        printf("Ingrese la opcion: ");

        if(scanf(" %d", &opcion) != 1){
            scanf("%*[^\n]");
            opcion = -1;
        }

        clean();

        switch(opcion){
            case 1:
                raiz = menuClientes(raiz, &cola);
            break;

            case 2:
                raizMedicamento = menuMedicamentos(raizMedicamento);
            break;

            case 3:
                menuAtencion(&cola, raiz);
            break;

            // se haran mas adelante
            case 4:
            case 5:
                printf("En construccion\n");
                pausa();
                clean();
            break;

            case 0:
                printf("Gracias por preferirnos.\n");
            break;

            default:
                printf("Opcion no valida, intente otra vez.\n\n");
            break;
        }
    }while(opcion != 0);

    return 0;
}