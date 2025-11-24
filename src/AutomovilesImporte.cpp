/*
====================================================================
IMPLEMENTACION: AutomovilesImporte.cpp
PROPOSITO: Implementacion de metodos base para todos los vehiculos
NOTA: setPrecioCompra(), setPrecioVenta(), setGanancias() son virtuales
      y se implementan en las clases derivadas (Vehiculo)
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/

#include "AutomovilesImporte.h"
#include <iostream>
using namespace std;

// Constructor: Inicializa todos los atributos a valores por defecto
AutomovilesImporte::AutomovilesImporte()
{
    marca = modelo = "";
    preciocompra = precioventa = ganancias = 0;
    cod_vehiculo = 0;
}

// Destructor
AutomovilesImporte::~AutomovilesImporte()
{
    // No requiere limpieza especial
}

// Metodo: setModelo()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Limpia buffer de entrada y pide modelo usando getline
// SALIDA: Asigna modelo al atributo privado
void AutomovilesImporte::setModelo(){
    fflush(stdin);
    cout<<"ingrese el modelo del vehiculo: ";
    getline(cin,modelo);
}

// Metodo: setMarca()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Limpia buffer de entrada y pide marca usando getline
// SALIDA: Asigna marca al atributo privado
void AutomovilesImporte::setMarca(){
    fflush(stdin);
    cout<<"ingrese la marca de su vehiculo: ";
    getline(cin,marca);
}

// Metodo: setPrecioCompra() - VIRTUAL
// ENTRADA: Ninguna (implementado en clases derivadas)
// PROCESO: Vacio en clase base
// SALIDA: Vacio
void AutomovilesImporte::setPrecioCompra(){
    // Implementado en clases derivadas
}

// Metodo: setPrecioVenta() - VIRTUAL
// ENTRADA: Ninguna (implementado en clases derivadas)
// PROCESO: Vacio en clase base
// SALIDA: Vacio
void AutomovilesImporte::setPrecioVenta(){
    // Implementado en clases derivadas
}

// Metodo: setGanancias() - VIRTUAL
// ENTRADA: venta (precio de venta), compra (precio de compra)
// PROCESO: Vacio en clase base (implementado en derivadas)
// SALIDA: Vacio
void AutomovilesImporte::setGanancias(long long venta, long long compra){
    // Implementado en clases derivadas
}

// Metodo: setFechaImporte()
// ENTRADA: Ninguna (lee del usuario mediante objeto Fechas)
// PROCESO: Llama a setFecha() del objeto fechaimporte que valida dia/mes/anio
// SALIDA: Asigna la fecha importacion
void AutomovilesImporte::setFechaImporte(){
    fechaimporte.setFecha("ingrese la fecha en la que se importo el vehiculo: ");
}

// Metodo: setCod_Vehiculo()
// ENTRADA: codigo (codigo generado en main)
// PROCESO: Asigna el codigo unico al vehiculo
// SALIDA: Modifica cod_vehiculo
void AutomovilesImporte::setCod_Vehiculo(int codigo){
    cod_vehiculo = codigo;
}

// Metodo: getModelo()
// ENTRADA: Ninguna
// PROCESO: Retorna el modelo
// SALIDA: String con modelo del vehiculo
string AutomovilesImporte::getModelo(){
    return modelo;
}

// Metodo: getMarca()
// ENTRADA: Ninguna
// PROCESO: Retorna la marca
// SALIDA: String con marca del vehiculo
string AutomovilesImporte::getMarca(){
    return marca;
}

// Metodo: getFechaImporte()
// ENTRADA: Ninguna
// PROCESO: Llama a getFecha() del objeto fechaimporte
// SALIDA: String con fecha en formato dd/mm/yyyy
string AutomovilesImporte::getFechaImporte(){
    return fechaimporte.getFecha();
}

// Metodo: getCod_Vehiculo()
// ENTRADA: Ninguna
// PROCESO: Retorna el codigo
// SALIDA: Entero con codigo unico del vehiculo
int AutomovilesImporte::getCod_Vehiculo(){
    return cod_vehiculo;
}

// Metodo: getInfo() - VIRTUAL
// ENTRADA: Ninguna
// PROCESO: Concatena informacion basica (modelo, marca, codigo, fecha)
// SALIDA: String con informacion formateada del vehiculo
string AutomovilesImporte::getInfo(){
    return "\nModelo = " + modelo + "\nMarca = " + marca + "\nCodigo Del Vehiculo = " + to_string(cod_vehiculo) + "\nFecha Importe = " + fechaimporte.getFecha();

}



