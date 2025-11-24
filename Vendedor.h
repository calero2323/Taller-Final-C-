/*
====================================================================
CLASE: Vendedor
PROPOSITO: Especializacion de Administrador para empleados vendedores
           Contiene: codigo, usuario, contrasena y sueldo
HERENCIA: Hereda de Administrador (tiene nombre, apellido, edad)
FUNCION: Vendedor autentica con usuario/contrasena para vender vehiculos
         Obtiene sueldo base + comisiones por ventas
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#ifndef VENDEDOR_H
#define VENDEDOR_H

#include "Administrador.h"

class Vendedor: public Administrador
{
    public:
        int codvendedor;  // Codigo identificador del vendedor
        
        Vendedor();  // Constructor
        virtual ~Vendedor();  // Destructor

        // CREDENCIALES Y DATOS LABORALES
        void setUsuario();       // Pide usuario para login del vendedor
        void setContrasena();    // Pide contrasena para login del vendedor
        void setSueldo();        // Pide sueldo base del vendedor
        void setCodVendedor(int);  // Asigna codigo unico al vendedor

        // GETTERS para obtener datos del vendedor
        string getUsuario();       // Retorna usuario para autenticacion
        string getContrasena();    // Retorna contrasena para autenticacion
        int getCodVendedor();      // Retorna codigo del vendedor
        long long getSueldo();     // Retorna sueldo base

    protected:

    private:
        string usuario, contrasena;  // Credenciales de login (privadas)
        long long sueldo;            // Sueldo base del vendedor (privado)
};

#endif // VENDEDOR_H
