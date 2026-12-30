#ifndef VENTAS_H
#define VENTAS_H

#include "tipos.h"

//PROTOTIPOS:

Venta *crearVenta(char fecha[], Cliente *cliente);

DetalleVenta *crearDetalle(Medicamento *medicamento, Lote *lote, int cantidad);

void agregarDetalle(Venta *venta, DetalleVenta *nuevo);

void agregarVenta(ListaVentas *ventas, Venta *nueva);

//Descontar stock ====================================

int cantidadEnVenta(Venta *venta, Lote *lote);

int stockDisponible(Venta *venta, Medicamento *medicamento);

int agregarMedicamento(Venta *venta, Medicamento *medicamento, int cantidad);

void confirmarVenta(ListaVentas *ventas, Venta *venta);

void liberarVenta(Venta *venta);


#endif