/*
====================================================================
CLASE: Administrador
PROPOSITO: Almacena credenciales y datos personales del administrador
           Contiene: usuario, contrasena, nombre, apellido, edad
HERENCIA: Base para Vendedor y Financiero (roles de empleados)
NOTA: nombre, apellido son PUBLIC (DEFECTO DE ENCAPSULACION - considerar cambiar a private)
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#ifndef ADMINISTRADOR_H
#define ADMINISTRADOR_H

#include <iostream>
using namespace std;

class Administrador
{
    public:
        // ATRIBUTOS PERSONALES (PUBLICOS - Defecto de diseño)
        string nombre, apellido;
        
        // CONSTRUCTOR Y DESTRUCTOR
        Administrador();  // Constructor: inicializa valores por defecto
        virtual ~Administrador();  // Destructor

        // SETTERS para asignar datos del administrador
        void setNombre();       // Pide nombre
        void setApellido();     // Pide apellido
        void setUsuario();      // Pide nombre de usuario para login
        void setContrasena();   // Pide contraseña para login
        void setEdad();         // Pide edad

        // GETTERS para obtener los datos del administrador
        string getNombre();
        string getApellido();
        string getUsuario();      // Retorna usuario para validacion
        string getContrasena();   // Retorna contraseña para validacion
        int getEdad();

    protected:

    private:
        string usuario, contrasena;  // Credenciales de acceso (privadas)
        int edad;                    // Edad del administrador (privada)
};

#endif // ADMINISTRADOR_H
