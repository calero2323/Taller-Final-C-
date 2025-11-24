/*
====================================================================
CLASE: Financiero
PROPOSITO: Especializacion de Administrador para empleados del area financiera
           Contiene: codigo, usuario, contrasena y sueldo
HERENCIA: Hereda de Administrador (tiene nombre, apellido, edad)
FUNCION: Financiero autentica con usuario/contrasena para registrar transacciones
         Obtiene acceso a registros de ventas y ganancias
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#ifndef FINANCIERO_H
#define FINANCIERO_H

#include "Administrador.h"

class Financiero: public Administrador
{
    public:
        int codfinanciero;  // Codigo identificador del financiero
        
        Financiero();  // Constructor
        virtual ~Financiero();  // Destructor

        // CREDENCIALES Y DATOS LABORALES
        void setUsuario();        // Pide usuario para login del financiero
        void setContrasena();     // Pide contrasena para login del financiero
        void setSueldo();         // Pide sueldo base del financiero
        void setCodFinanciero(int);  // Asigna codigo unico al financiero

        // GETTERS para obtener datos del financiero
        string getUsuario();       // Retorna usuario para autenticacion
        string getContrasena();    // Retorna contrasena para autenticacion
        int getCodFinanciero();    // Retorna codigo del financiero
        long long getSueldo();     // Retorna sueldo base

    protected:
        long long sueldo;  // Sueldo base del financiero (protegido)

    private:
        string usuario, contrasena;  // Credenciales de login (privadas)
};

#endif // FINANCIERO_H
