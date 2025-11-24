/*
====================================================================
IMPLEMENTACION: Sedan.cpp
PROPOSITO: Implementacion de metodos especializados para Sedan
FORMULA PRECIO: Sedan agrega +5% en compra, +15% en venta
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#include "Sedan.h"
#include "iostream"
using namespace std;

// Constructor: Inicializa numero de airbags a 0
Sedan::Sedan()
{
    numairbags = 0;
}

// Destructor
Sedan::~Sedan()
{
    // No requiere limpieza especial
}

// Metodo: setNumAirbags()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Pide cantidad de bolsas de aire del sedan
// SALIDA: Asigna numairbags
void Sedan::setNumAirbags(){
    cout<<"ingrese la cantidad de bolsas de aire extra que posee el vehiculo: ";
    cin>>numairbags;
}

// Metodo: setPrecioCompra() - Especializado para Sedan
// ENTRADA: Ninguna (lee del usuario mediante Vehiculo::setPrecioCompra)
// PROCESO: Llama al metodo base, luego agrega 5% (preciocompra * 1.05)
// SALIDA: Modifica preciocompra con incremento de 5%
void Sedan::setPrecioCompra(){
    Vehiculo::setPrecioCompra();
    preciocompra = preciocompra + (preciocompra * 0.05);
}

// Metodo: setPrecioVenta() - Especializado para Sedan
// ENTRADA: Ninguna (lee del usuario mediante Vehiculo::setPrecioVenta)
// PROCESO: Llama al metodo base, luego agrega 15% de ganancia
// SALIDA: Modifica precioventa con incremento de 15%
void Sedan::setPrecioVenta(){
    Vehiculo::setPrecioVenta();
    precioventa = precioventa + (precioventa * 0.15);
}

// Metodo: setGanancias()
// ENTRADA: compra (precio de compra), venta (precio de venta)
// PROCESO: Calcula ganancias = venta - compra
// SALIDA: Asigna ganancias
void Sedan::setGanancias(long long compra, long long venta){
    ganancias = venta - compra;
}

// Metodo: getNumAirbags()
// ENTRADA: Ninguna
// SALIDA: Retorna numero de airbags del sedan
int Sedan::getNumAirbags(){ return numairbags; }

// Metodo: getInfo()
// ENTRADA: Ninguna
// PROCESO: Concatena info del vehiculo base + numero de airbags
// SALIDA: String con informacion completa del sedan
string Sedan::getInfo(){
    return Vehiculo::getInfo() + "\nNumero De Bolsas De Seguridad  = " + to_string(numairbags);
}
