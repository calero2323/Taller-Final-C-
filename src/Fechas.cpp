/*
====================================================================
IMPLEMENTACION: Fechas.cpp
PROPOSITO: Implementacion de metodos para validar y almacenar fechas
VALIDACION: Dia 1-31, Mes 1-12, Anio >= 1900
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5
====================================================================
*/
#include "Fechas.h"
#include <iostream>
#include <string>
using namespace std;

// Constructor por defecto: inicializa fecha a 0/0/0
Fechas::Fechas()
{
    dia = mes = anio = 0;
}

// Constructor con parametros: inicializa con valores proporcionados
Fechas::Fechas(int d, int m, int a)
{
    dia = d;
    mes = m;
    anio = a;
}

// Destructor
Fechas::~Fechas()
{
    // No requiere limpieza especial
}

// Metodo: setFecha(string) - Lee fecha interactivamente con validacion
// ENTRADA: mensaje - String que se muestra al usuario como guia
// PROCESO: 
//   1. Valida dia entre 1-31 (repreguntas si es invalido)
//   2. Valida mes entre 1-12 (repreguntas si es invalido)
//   3. Valida anio >= 1900 (repreguntas si es invalido)
//   4. Utiliza variable booleana p como bandera de control del bucle
// SALIDA: Asigna dia, mes, anio privadamente
void Fechas::setFecha(string mensaje){
    bool p = true;  // Bandera de control de bucles de validacion
    cout<<mensaje<<endl<<endl;
    
    // Bucle 1: Validar dia (1-31)
    while (p == true){
        cout<<"ingrese el dia: ";
        cin>>dia;
        if (dia > 31 || dia < 1){
            cout<<"fecha ingresada erronea, los dias no deben ser mayores que 31 ni menores que 0, pruebe de nuevo"<<endl<<endl;
        }else{
            p = false;  // Dia valido, salir del bucle
        }
    }
    
    // Bucle 2: Validar mes (1-12)
    while (p == false){
        cout<<"ingrese el mes: ";
        cin>>mes;
        if (mes > 12 || mes < 1){
            cout<<"el mes ingresado es invalido, el mes no puede ser mayor que 12 ni menor que 0, pruebe de nuevo"<<endl<<endl;
        }else{
            p = true;  // Mes valido, salir del bucle
        }
    }
    
    // Bucle 3: Validar anio (>= 1900)
    while (p == true){
        cout<<"ingrese el anio: ";
        cin>>anio;
        if (anio < 1900){
            cout<<"no es valido el anio ingresado, debe ser mayor a 1900, pruebe de nuevo"<<endl<<endl;
        }else{
            p = false;  // Anio valido, salir del bucle
        }
    }
}

// Metodo: setFecha(int, int, int) - Asigna fecha directamente sin validacion
// ENTRADA: d (dia), m (mes), a (anio)
// PROCESO: Asigna directamente los valores a los atributos privados
// SALIDA: Modifica dia, mes, anio
void Fechas::setFecha(int d, int m, int a){
    dia = d;
    mes = m;
    anio = a;
}

// Metodo: getFecha() - Retorna fecha formateada como string
// ENTRADA: Ninguna
// PROCESO: Convierte dia, mes, anio a string y los concatena con "/" como separador
// SALIDA: Retorna string con formato "dd/mm/yyyy"
string Fechas::getFecha(){
    return to_string(dia) + "/" + to_string(mes) + "/" + to_string(anio);
}
