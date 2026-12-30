#ifndef UTILS_H
#define UTILS_H

void clean();
void pausa();

// Convierte dd/mm/aaaa en aaaammdd para poder comparar fechas
// Usamos en lotes.c
int fechaANumero(char fecha[]);

#endif