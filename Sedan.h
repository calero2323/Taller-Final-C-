/*
====================================================================
CLASE: Sedan
PROPOSITO: Especializacion de Vehiculo para autos tipo sedan
           Agrega numero de bolsas de aire como atributo especifico
HERENCIA: Hereda de Vehiculo
PRECIOS: 
  - Compra: Precio Importe * 1.05 (5% incremento)
  - Venta: Precio Compra * 1.15 (15% ganancia)
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#ifndef SEDAN_H
#define SEDAN_H
#include <iostream>
using namespace std;

#include "Vehiculo.h"

class Sedan: public Vehiculo
{
    public:
        Sedan();  // Constructor
        virtual ~Sedan();  // Destructor

        // ATRIBUTO ESPECIFICO DEL SEDAN
        void setNumAirbags();  // Pide cantidad de bolsas de aire de seguridad

        // PRECIOS ESPECIALIZADOS PARA SEDAN
        // Sedan tiene incremento +5% en compra, +15% en venta
        void setPrecioCompra();   // precio_compra = base * 1.05
        void setPrecioVenta();    // precio_venta = precio_compra * 1.15
        void setGanancias(long long, long long);  // Calcula ganancia = venta - compra

        // GETTER para obtener bolsas de aire
        int getNumAirbags();
        
        // Retorna informacion completa del sedan
        string getInfo();

    protected:

    private:
        int numairbags;  // Cantidad de bolsas de aire en el sedan
};

#endif // SEDAN_H
