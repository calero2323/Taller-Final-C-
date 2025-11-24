/*
====================================================================
CLASE: AutomovilesImporte
PROPOSITO: Clase base que almacena datos comunes de todos los vehiculos
           Contiene: marca, modelo, fecha importacion, codigo, precios
HERENCIA: Base para Vehiculo (que a su vez hereda a Sedan, SUV, Deportivo)
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/

#ifndef AUTOMOVILESIMPORTE_H
#define AUTOMOVILESIMPORTE_H
#include <iostream>
using namespace std;
#include "Fechas.h"

class AutomovilesImporte
{
    public:
        Fechas fechaimporte; // Fecha cuando se importo el vehiculo

        AutomovilesImporte();  // Constructor: inicializa valores por defecto
        virtual ~AutomovilesImporte();

        // DATOS BASICOS DEL VEHICULO
        void setModelo();      // Pide modelo del vehiculo
        void setMarca();       // Pide marca del vehiculo
        
        // PRECIOS Y GANANCIAS (virtuales para permitir polimorfismo)
        virtual void setPrecioCompra();  // Pide precio de compra (implementado en derivadas)
        virtual void setPrecioVenta();   // Pide precio de venta (implementado en derivadas)
        virtual void setGanancias(long long, long long); // Calcula ganancia = venta - compra
        
        // FECHA E IDENTIFICADOR
        void setFechaImporte();     // Pide fecha de importacion del vehiculo
        void setCod_Vehiculo(int);  // Asigna codigo unico (generado en main)
        
        // GETTERS para obtener los datos
        string getModelo();
        string getMarca();
        string getFechaImporte();
        int getCod_Vehiculo();
        virtual string getInfo();  // Retorna informacion completa del vehiculo

    protected:
        // Estos atributos son accesibles por clases derivadas (Vehiculo)
        long long precioventa;   // Precio final de venta
        long long ganancias;     // Ganancia obtenida (venta - compra)
        long long preciocompra;  // Precio pagado en importacion

    private:
        int cod_vehiculo;     // Codigo identificador unico del vehiculo
        string modelo, marca; // Datos basicos del vehiculo
};

#endif // AUTOMOVILESIMPORTE_H
