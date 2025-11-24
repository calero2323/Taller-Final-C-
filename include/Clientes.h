/*
====================================================================
CLASE: Clientes
PROPOSITO: Almacena informacion de los clientes que compran vehiculos
           Contiene: nombre, apellido, numero documento, fecha nacimiento
VALIDACION: Numero de documento debe ser exactamente 10 digitos
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#ifndef CLIENTES_H
#define CLIENTES_H
#include <iostream>
using namespace std;
#include "Fechas.h"

class Clientes
{
    public:
        Clientes();  // Constructor
        virtual ~Clientes();  // Destructor

        // DATOS PERSONALES DEL CLIENTE
        void setNumDocumento();        // Pide y valida numero de documento (exactamente 10 digitos)
        void setNombre();              // Pide nombre del cliente
        void setApellido();            // Pide apellido del cliente
        void setFechaNacimiento();     // Pide fecha de nacimiento (valida fecha)
        void setCod_Cliente(int);      // Asigna codigo unico (generado en main)

        // GETTERS para obtener los datos del cliente
        long long getNumDocumento();
        string getNombre();
        string getApellido();
        string getFechaNacimiento();
        int getCod_Cliente();

    protected:

    private:
        long long numdocumento;     // Numero de documento (validado en 10 digitos)
        string nombre, apellido;    // Nombre y apellido del cliente
        int cod_cliente;            // Codigo identificador unico del cliente
        Fechas fechanacimiento;     // Fecha de nacimiento del cliente
};

#endif // CLIENTES_H
