/*
====================================================================
IMPLEMENTACION: Clientes.cpp
PROPOSITO: Implementacion de metodos para almacenar datos de clientes
VALIDACION: Numero de documento debe ser exactamente 10 digitos
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#include "Clientes.h"
#include <iostream>
using namespace std;

// Constructor: Inicializa valores por defecto
Clientes::Clientes()
{
    nombre = apellido = "";
    numdocumento = 0;
    cod_cliente = 0;
}

// Destructor
Clientes::~Clientes()
{
    // No requiere limpieza especial
}

// Metodo: setNumDocumento()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Valida que numero de documento tenga exactamente 10 digitos
//          Rango valido: 1000000000 a 9999999999
//          Si es invalido, repreguntas hasta que sea valido
// SALIDA: Asigna numdocumento
void Clientes::setNumDocumento(){
    bool p = false;
    while (p == false){
        cin.ignore();
        cout<<"ingrese su numero de documento: ";
        cin>>numdocumento;
        if (numdocumento < 1000000000 || numdocumento > 9999999999){
            cout<<"el numero de documento debe tener exactamente 10 digitos, ingrese su numero de documento valido"<<endl<<endl;
        }else{
            p = true;
        }
    }
}

// Metodo: setNombre()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Limpia buffer y pide nombre usando getline
// SALIDA: Asigna nombre
void Clientes::setNombre(){
    fflush(stdin);
    cout<<"ingrese su nombre: ";
    getline(cin, nombre);
}

// Metodo: setApellido()
// ENTRADA: Ninguna (lee del usuario)
// PROCESO: Limpia buffer y pide apellido usando getline
// SALIDA: Asigna apellido
void Clientes::setApellido(){
    fflush(stdin);
    cout<<"ingrese su apellido: ";
    getline(cin, apellido);
}

// Metodo: setFechaNacimiento()
// ENTRADA: Ninguna (lee del usuario mediante objeto Fechas)
// PROCESO: Llama a setFecha() del objeto fechanacimiento
// SALIDA: Asigna fecha de nacimiento
void Clientes::setFechaNacimiento(){
    fechanacimiento.setFecha("ingrese la fecha de su nacimiento: ");
}

// Metodo: setCod_Cliente()
// ENTRADA: codigo (codigo generado en main)
// PROCESO: Asigna el codigo unico al cliente
// SALIDA: Modifica cod_cliente
void Clientes::setCod_Cliente(int codigo){
    cod_cliente = codigo;
}

// GETTERS - Retornan datos del cliente
long long Clientes::getNumDocumento(){
    return numdocumento;
}

// Metodo: getNombre()
// ENTRADA: Ninguna
// SALIDA: Retorna nombre del cliente
string Clientes::getNombre(){
    return nombre;
}

// Metodo: getApellido()
// ENTRADA: Ninguna
// SALIDA: Retorna apellido del cliente
string Clientes::getApellido(){
    return apellido;
}

// Metodo: getFechaNacimiento()
// ENTRADA: Ninguna
// SALIDA: Retorna fecha en formato dd/mm/yyyy
string Clientes::getFechaNacimiento(){
    return fechanacimiento.getFecha();
}

// Metodo: getCod_Cliente()
// ENTRADA: Ninguna
// SALIDA: Retorna codigo unico del cliente
int Clientes::getCod_Cliente(){
    return cod_cliente;
}
