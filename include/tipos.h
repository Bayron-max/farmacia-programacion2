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

    struct Cliente *izq;    // hijo con cedula menor
    struct Cliente *der;    // hijo con cedula mayor

}Cliente;

#endif