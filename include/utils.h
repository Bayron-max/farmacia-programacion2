#ifndef UTILS_H
#define UTILS_H

void clean();
void pausa();

// Convierte dd/mm/aaaa en aaaammdd para poder comparar fechas
// Usamos en lotes.c
int fechaANumero(char fecha[]);

// VALIDAR FECHA
int validarFecha(char fecha[]);

void leerFecha(char fecha[]);

int fechaADias(char fecha[]);


#endif