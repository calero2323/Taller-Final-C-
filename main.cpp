/*
====================================================================
ARCHIVO PRINCIPAL: main.cpp
PROPOSITO: Orquestacion de la aplicacion completa de concesionario
           Maneja menu interactivo, entrada de datos y transacciones
SISTEMA: Gestiona vehiculos, clientes, vendedores, financiero y ganancias
DESARROLLADORES: 
Juan Jose Calero Duque - 202551118-2724
Juan David Lenis       - 202551233-2724
Jhon Eyde Gil          - 202551299-2724
Sebastian Cuartas      - 202551342-2724
VESION: 1.5

FLUJO PRINCIPAL:
1. Ingresa credenciales del administrador
2. Ingresa vendedores y auxiliares financieros  
3. Ingresa vehiculos al inventario (Sedan/SUV/Deportivo)
4. Vendedores venden vehiculos a clientes
5. Sistema calcula ganancias automaticamente
6. Financiero consulta reportes de ganancias

ESTRUCTURA DE DATOS GLOBAL:
- INVENTARIO: datos_Sedan, datos_suv, datos_deportivo, Datos_Automoviles
- VENDIDOS: Sedan_vendidos, suv_vendidos, deportivo_vendidos
- EMPLEADOS: Datos_Vendedores, datos_financieros
- CLIENTES: Datos_Clientes
- ESTADO: ganancias (acumulada), siguienteCodigoVehiculo (contador)
====================================================================
*/
#include <iostream>
using namespace std;

//implementacion de clases
#include "Administrador.h"
#include "Vendedor.h"
#include "Financiero.h"
#include "AutomovilesImporte.h"
#include "Clientes.h"
#include "Fechas.h"
#include "Sedan.h"
#include "SUV.h"
#include "Deportivo.h"
#include <vector>
#include <conio.h> //libreria para getche() en Windows

// =====================================================================================
// DATOS GLOBALES: Inventarios, registros de ventas y estado del sistema
// =====================================================================================
vector <AutomovilesImporte>  Datos_Automoviles;  // Contenedor base (historico)
vector <Sedan> datos_Sedan;                      // Inventario de Sedanes
vector <SUV> datos_suv;                          // Inventario de SUVs
vector <Deportivo> datos_deportivo;              // Inventario de Deportivos
vector <Sedan> Sedan_vendidos;                   // Registro de Sedanes vendidos
vector <SUV> suv_vendidos;                       // Registro de SUVs vendidos
vector <Deportivo> deportivo_vendidos;           // Registro de Deportivos vendidos

vector <Vendedor> Datos_Vendedores;              // Lista de vendedores registrados
vector <Financiero> datos_financieros;           // Lista de auxiliares financieros
vector <Clientes> Datos_Clientes;                // Lista de clientes registrados
Administrador objadmin;                          // Datos del administrador principal

long long ganancias = 0;                         // Acumulado global de ganancias
int siguienteCodigoVehiculo = 1;                 // Contador para codigos unicos de vehiculos

// =====================================================================================
// FUNCIONES UTILITARIAS
// =====================================================================================

// Funcion: pausa()
// PROPOSITO: Detiene la ejecucion y limpia pantalla entre menús
// ENTRADA: Ninguna
// PROCESO: Ejecuta system("pause") y system("cls") para legibilidad
// SALIDA: Ninguna
void pausa(){
    system("pause");
    system("cls");
}

// =====================================================================================
// FUNCIONES DE INGRESO DE DATOS PRINCIPALES
// =====================================================================================

// Funcion: ingreso_administrador()
// PROPOSITO: Captura credenciales del administrador principal
// ENTRADA: Lee del usuario (nombre, apellido, edad, usuario, contrasena)
// PROCESO: 
//   1. Llama a los setters del objeto Administrador
//   2. Almacena datos en objeto global objadmin
// SALIDA: objadmin completamente inicializado
void ingreso_administrador(){
    system("cls");
    cout<<"--------------------------------------------INGRESO DATOS ADMIN--------------------------------------------"<<endl<<endl;
    objadmin.setNombre();
    objadmin.setApellido();
    objadmin.setEdad();
    objadmin.setUsuario();
    objadmin.setContrasena();
    pausa();
}

void ingreso_vendedor(){
    system("cls");
    cout<<"----------------------------------------------INGRESO DE VENDEDOR----------------------------------------------"<<endl<<endl;
    // Funcion: ingreso_vendedor()
    // PROPOSITO: Captura datos de un nuevo vendedor y lo agrega a registro
    // ENTRADA: Lee del usuario (nombre, apellido, edad, sueldo, usuario, contrasena)
    // PROCESO: 
    //   1. Crea objeto Vendedor temporal
    //   2. Asigna codigo autoincremental (1, 2, 3, ...)
    //   3. Solicita todos los datos del vendedor
    //   4. Agrega a vector Datos_Vendedores
    // SALIDA: Vendedor registrado en sistema
    Vendedor objvend;
    if(Datos_Vendedores.empty()){
        int codigo_vendedor;
        if (Datos_Vendedores.empty()){
            objvend.setCodVendedor(1);
        }else{
            Vendedor ultivendedor = Datos_Vendedores.back();
            codigo_vendedor = ultivendedor.getCodVendedor()+1;
            objvend.setCodVendedor(codigo_vendedor);
        }
        objvend.setNombre();
        objvend.setApellido();
        objvend.setEdad();
        objvend.setSueldo();
        objvend.setUsuario();
        objvend.setContrasena();
        Datos_Vendedores.push_back(objvend);
    }else{
        Vendedor objval;
        int codigo_vendedor;
        if (Datos_Vendedores.empty()){
            objvend.setCodVendedor(1);
        }else{
            Vendedor ultivendedor = Datos_Vendedores.back();
            codigo_vendedor = ultivendedor.getCodVendedor()+1;
            objvend.setCodVendedor(codigo_vendedor);
        }
        objvend.setNombre();
        objvend.setApellido();
        objvend.setEdad();
        objvend.setSueldo();
        int n = Datos_Vendedores.size();
        bool p = true;
        while (p == true){
            objvend.setUsuario();
            objvend.setContrasena();
            for (int i = 0; i < n; i++){
                objval = Datos_Vendedores.at(i);
                if (objvend.getUsuario() == objval.getUsuario()){
                    cout<<"El Nombre De Usuario Ingresado Ya Esta Registrado, Intente Con Otro."<<endl;
                    p = true;
                    break;
                }else{
                    p = false;
                }
            }
        }
        Datos_Vendedores.push_back(objvend);
    }
    pausa();
}

// Funcion: ingreso_financiero()
// PROPOSITO: Captura datos de nuevo auxiliar financiero y lo agrega a registro
// ENTRADA: Lee del usuario (nombre, apellido, edad, sueldo, usuario, contrasena)
// PROCESO: 1. Crea objeto Financiero 2. Asigna codigo 3. Valida usuario unico 4. Agrega a vector
// SALIDA: Auxiliar financiero registrado
void ingreso_financiero(){
    system("cls");
    cout<<"----------------------------------------------INGRESO DE AUXILIAR FINANCIERO----------------------------------------------"<<endl<<endl;
    Financiero objfinan;
    if(datos_financieros.empty()){
        int codigofinanciero;
        if (datos_financieros.empty()){
            objfinan.setCodFinanciero(1);
        }else{
            Financiero ultimofinanciero = datos_financieros.back();
            codigofinanciero = ultimofinanciero.getCodFinanciero()+1;
            objfinan.setCodFinanciero(codigofinanciero);
        }
        objfinan.setNombre();
        objfinan.setApellido();
        objfinan.setEdad();
        objfinan.setSueldo();
        objfinan.setUsuario();
        objfinan.setContrasena();
        datos_financieros.push_back(objfinan);
    }else{
        int codigofinanciero;
        if (datos_financieros.empty()){
            objfinan.setCodFinanciero(1);
        }else{
            Financiero ultimofinanciero = datos_financieros.back();
            codigofinanciero = ultimofinanciero.getCodFinanciero()+1;
            objfinan.setCodFinanciero(codigofinanciero);
        }
        Financiero objval;
        objfinan.setNombre();
        objfinan.setApellido();
        objfinan.setEdad();
        objfinan.setSueldo();
        int n = datos_financieros.size();
        bool p = true;
        while (p == true){
            objfinan.setUsuario();
            objfinan.setContrasena();
            for (int i = 0; i < n; i++){
                objval = datos_financieros.at(i);
                if (objfinan.getUsuario() == objval.getUsuario()){
                    cout<<"El Nombre De Usuario Ingresado Ya Esta Registrado, Intente Con Otro."<<endl;
                    p = true;
                    break;
                }else{
                    p = false;
                }
            }
        }
        datos_financieros.push_back(objfinan);
    }
    pausa();
}

// Funcion: imprimir_vendedores()
// PROPOSITO: Muestra lista completa de vendedores registrados
// ENTRADA: Ninguna
// PROCESO: Verifica si hay vendedores y los itera mostrando sus datos
// SALIDA: Lista formateada en pantalla
void imprimir_vendedores(){
    system("cls");
    if (Datos_Vendedores.empty()){
        cout<<"No Se Encuentran Vendedores Registrados, Ingrese Al Menos Un Vendedor Para Acceder A Esta Opcion."<<endl;
    }else{
        cout<<"---------------------------------------------------DATOS VENDEDORES---------------------------------------------------"<<endl<<endl;
        Vendedor objimpri;
        int n = Datos_Vendedores.size();
        for (int i = 0; i < n; i ++){
            objimpri = Datos_Vendedores.at(i);
            cout<<"---------------------------------------"<<endl;
            cout<<"Codigo Del Vendedor: "<<objimpri.getCodVendedor()<<endl;
            cout<<"Nombre Del Vendedor: "<<objimpri.getNombre()<<endl;
            cout<<"Apellido Del Vendedor: "<<objimpri.getApellido()<<endl;
            cout<<"Edad Del Vendedor: "<<objimpri.getEdad()<<endl;
            cout<<"Sueldo: "<<objimpri.getSueldo()<<endl;
        }
    }
    pausa();
}

// Funcion: imprimir_financieros()
// PROPOSITO: Muestra lista completa de auxiliares financieros registrados
// ENTRADA: Ninguna
// PROCESO: Verifica si hay financieros y los itera mostrando sus datos
// SALIDA: Lista formateada en pantalla
void imprimir_financieros(){
    system("cls");
    if (datos_financieros.empty()){
        cout<<"No Se Encuentran Auxiliares Financieros Registrados, Ingrese Al Menos Un Auxiliar Financiero Para Acceder A Esta Opcion."<<endl;
    }else{
        cout<<"---------------------------------------------------DATOS AUXIIARES FINANCIEROS---------------------------------------------------"<<endl<<endl;
        Financiero objimpri;
        int n = datos_financieros.size();
        for (int i = 0; i < n; i ++){
            objimpri = datos_financieros.at(i);
            cout<<"---------------------------------------"<<endl;
            cout<<"Codigo Del Auxiliar Financiero: "<<objimpri.getCodFinanciero()<<endl;
            cout<<"Nombre Del Auxiliar Financiero: "<<objimpri.getNombre()<<endl;
            cout<<"Apellido Del Auxiliar Financiero: "<<objimpri.getApellido()<<endl;
            cout<<"Edad Del Auxiliar Financiero: "<<objimpri.getEdad()<<endl;
            cout<<"Sueldo: "<<objimpri.getSueldo()<<endl;
        }
    }
    pausa();
}

void buscar_vendedor(){
    system("cls");
    if (Datos_Vendedores.empty()){
        cout<<"No Se Encuentran Vendedores Registrados, Ingrese Al Menos Un Vendedor Para Acceder A Esta Opcion."<<endl;
    }else{
        // Funcion: buscar_vendedor()
        // PROPOSITO: Busca y muestra datos detallados de un vendedor por codigo (incluyendo credenciales)
        // ENTRADA: Codigo del vendedor a buscar
        // PROCESO: 1. Pide codigo 2. Itera vector 3. Muestra todos los datos si encuentra coincidencia
        // SALIDA: Datos del vendedor encontrado o mensaje de error
        cout<<"----------------------------------BUSCAR DATOS DE VENDEDORES----------------------------------"<<endl<<endl;
        cout<<"Esta Opcion Ademas De Permitir Buscar Los Datos De Un Unico Vendedor Tambien Muestra Datos Privados Como La Contraseña Y Usuario."<<endl;
        Vendedor objbusc;
        bool encontrado = false;
        int buscar;
        cout<<"Ingrese El Codigo Del Vendedor Que Desea Buscar: ";
        cin>>buscar;
        int n = Datos_Vendedores.size();
        for (int i = 0; i < n; i++){
            objbusc = Datos_Vendedores.at(i);
            if (objbusc.getCodVendedor() == buscar){
                encontrado = true;
                cout<<"Codigo Del Vendedor: "<<objbusc.getCodVendedor()<<endl;
                cout<<"Nombre Del Vendedor: "<<objbusc.getNombre()<<endl;
                cout<<"Apellido Del Vendedor: "<<objbusc.getApellido()<<endl;
                cout<<"Edad Del Vendedor: "<<objbusc.getEdad()<<endl;
                cout<<"Usuario Del Vendedor: "<<objbusc.getUsuario()<<endl;
                cout<<"Contraseña Del Vendedor: "<<objbusc.getContrasena()<<endl;
                cout<<"Sueldo: "<<objbusc.getSueldo()<<endl;
            }
        }
        if (!encontrado){
            cout<<"No Se Ha Encontrado Algun Vendedor Con Este Codigo."<<endl;
        }
    }
    pausa();
}

// Funcion: buscar_financiero()
// PROPOSITO: Busca y muestra datos detallados de auxiliar financiero por codigo (incluyendo credenciales)
// ENTRADA: Codigo del financiero a buscar
// PROCESO: 1. Pide codigo 2. Itera vector datos_financieros 3. Muestra todos los datos si encuentra
// SALIDA: Datos del financiero encontrado o mensaje de error
void buscar_financiero(){
    system("cls");
    if (datos_financieros.empty()){
        cout<<"No Se Encuentran Auxiliares Financieros Registrados, Ingrese Al Menos Un Vendedor Para Acceder A Esta Opcion."<<endl;
    }else{
        cout<<"----------------------------------BUSCAR DATOS DE AUXILIARES FINANCIEROS----------------------------------"<<endl<<endl;
        cout<<"Esta Opcion Ademas De Permitir Buscar Los Datos De Un Unico Auxiliar Financiero Tambien Muestra Datos Privados Como La Contraseña Y Usuario."<<endl;
        Financiero objbusc;
        bool encontrado = false;
        int buscar;
        cout<<"Ingrese El Codigo Del Auxiliar Financiero Que Desea Buscar: ";
        cin>>buscar;
        int n = datos_financieros.size();
        for (int i = 0; i < n; i++){
            objbusc = datos_financieros.at(i);
            if (objbusc.getCodFinanciero() == buscar){
                encontrado = true;
                cout<<"Codigo Del Auxiliar Financiero: "<<objbusc.getCodFinanciero()<<endl;
                cout<<"Nombre Del Auxiliar Financiero: "<<objbusc.getNombre()<<endl;
                cout<<"Apellido Del Auxiliar Financiero: "<<objbusc.getApellido()<<endl;
                cout<<"Edad Del Auxiliar Financiero: "<<objbusc.getEdad()<<endl;
                cout<<"Usuario Del Auxiliar Financiero: "<<objbusc.getUsuario()<<endl;
                cout<<"Contraseña Del Auxiliar Financiero: "<<objbusc.getContrasena()<<endl;
                cout<<"Sueldo: "<<objbusc.getSueldo()<<endl;
            }
        }
        if (!encontrado){
            cout<<"No Se Ha Encontrado Algun Auxiliar Financiero Con Este Codigo."<<endl;
        }
    }
    pausa();
}


// Funcion: modifi_vendedor()
// PROPOSITO: Modificar datos de un vendedor existente (nombre, apellido, edad, sueldo, usuario, contrasena)
// ENTRADA: Codigo de vendedor ingresado por usuario; nuevos valores capturados via setters (setNombre, setUsuario, etc)
// PROCESO: Busca vendedor por codigo en vector Datos_Vendedores; valida que usuario sea unico; solicita confirmacion (s/n)
// SALIDA: Si confirma, actualiza registro en vector; muestra mensaje de exito o cancela sin guardar
void modifi_vendedor(){
    system("cls");
    if (Datos_Vendedores.empty()){
        cout<<"No Se Encuentran Datos De Ningun Vendedor Que Se Haya Ingresado, Ingrese Al Menos Los Datos De 1 Vendedor Para Acceder A Esta Opcion."<<endl;
    }else{
    int busqueda;
        Vendedor obj_modifi;
        bool encontrado = false;
        cout<<"---------------------------------------MODIFICACION DATOS VENDEDOR---------------------------------------"<<endl<<endl;
        cout<<"ingrese el codigo del Vendedor al que le desea cambiar los datos: ";
        cin>>busqueda;
        int n = Datos_Vendedores.size();
        for (int i = 0; i < n; i++){
            obj_modifi = Datos_Vendedores.at(i);
            if (busqueda == obj_modifi.getCodVendedor()){
                encontrado = true;
                cout<<"ingrese los nuevos datos: "<<endl<<endl;
                Vendedor objval;
                obj_modifi.setNombre();
                obj_modifi.setApellido();
                obj_modifi.setEdad();
                obj_modifi.setSueldo();
                int n = Datos_Vendedores.size();
                bool p = true;
                while (p == true){
                    obj_modifi.setUsuario();
                    obj_modifi.setContrasena();
                    for (int i = 0; i < n; i++){
                        objval = Datos_Vendedores.at(i);
                        if (obj_modifi.getUsuario() == objval.getUsuario()){
                            cout<<"El Nombre De Usuario Ingresado Ya Esta Registrado, Intente Con Otro."<<endl;
                            p = true;
                            break;
                        }else{
                            p = false;
                        }
                    }
                }
                char respuesta;
                bool correcto = false;
                while (correcto == false){
                    fflush(stdin);
                    cout<<"estas seguro que estos son los datos que desea guardar?(s/n)";
                    respuesta = getche();
                    if (respuesta == 's' || respuesta == 'n' || respuesta == 'S' || respuesta == 'N'){
                        correcto = true;
                    }else{
                        cout<<endl<<"ingrese una opcion valida";
                    }
                }
                if (respuesta == 's' || respuesta == 'S'){
                    Datos_Vendedores[i] = obj_modifi;
                    cout<<endl<<"se han cambiado los datos exitosamente para el vendedor con codigo"<<obj_modifi.getCodVendedor()<<endl;
                }else{
                    cout<<endl<<"no se han guardado los cambios"<<endl;
                }
            }
        }
        if (!encontrado){
            cout<<"el codigo ingresado no se pudo encontrado, por favor intente con otro codigo"<<endl;
        }
    }
    pausa();
}

// Funcion: modifi_financiero()
// PROPOSITO: Modificar datos de un auxiliar financiero existente (nombre, apellido, edad, sueldo, usuario, contrasena)
// ENTRADA: Codigo de auxiliar ingresado por usuario; nuevos valores capturados via setters
// PROCESO: Busca auxiliar por codigo en vector datos_financieros; valida que usuario sea unico; solicita confirmacion
// SALIDA: Si confirma, actualiza registro en vector; muestra mensaje de exito o cancela sin guardar
void modifi_financiero(){
    system("cls");
    if (datos_financieros.empty()){
        cout<<"No Se Encuentran Datos De Ningun Auxiliar Financiero Que Se Haya Ingresado, Ingrese Al Menos Los Datos De 1 Auxiliar Financiero Para Acceder A Esta Opcion."<<endl;
    }else{
    int busqueda;
        Financiero obj_modifi;
        bool encontrado = false;
        cout<<"---------------------------------------MODIFICACION DATOS AUXILIAR FINANCIERO---------------------------------------"<<endl<<endl;
        cout<<"ingrese el codigo del Vendedor al que le desea cambiar los datos: ";
        cin>>busqueda;
        int n = datos_financieros.size();
        for (int i = 0; i < n; i++){
            obj_modifi = datos_financieros.at(i);
            if (busqueda == obj_modifi.getCodFinanciero()){
                encontrado = true;
                cout<<"ingrese los nuevos datos: "<<endl<<endl;
                Financiero objval;
                obj_modifi.setNombre();
                obj_modifi.setApellido();
                obj_modifi.setEdad();
                obj_modifi.setSueldo();
                int n = datos_financieros.size();
                bool p = true;
                while (p == true){
                    obj_modifi.setUsuario();
                    obj_modifi.setContrasena();
                    for (int i = 0; i < n; i++){
                        objval = datos_financieros.at(i);
                        if (obj_modifi.getUsuario() == objval.getUsuario()){
                            cout<<"El Nombre De Usuario Ingresado Ya Esta Registrado, Intente Con Otro."<<endl;
                            p = true;
                            break;
                        }else{
                            p = false;
                        }
                    }
                }
                char respuesta;
                bool correcto = false;
                while (correcto == false){
                    fflush(stdin);
                    cout<<"estas seguro que estos son los datos que desea guardar?(s/n)";
                    respuesta = getche();
                    if (respuesta == 's' || respuesta == 'n' || respuesta == 'S' || respuesta == 'N'){
                        correcto = true;
                    }else{
                        cout<<endl<<"ingrese una opcion valida";
                    }
                }
                if (respuesta == 's' || respuesta == 'S'){
                    datos_financieros[i] = obj_modifi;
                    cout<<endl<<"se han cambiado los datos exitosamente para el Auxiliar Financiero con codigo"<<obj_modifi.getCodFinanciero()<<endl;
                }else{
                    cout<<endl<<"no se han guardado los cambios"<<endl;
                }
            }
        }
        if (!encontrado){
            cout<<"el codigo ingresado no se pudo encontrado, por favor intente con otro codigo"<<endl;
        }
    }
    pausa();
}

// Ingreso de vehículo Sedan:
// - Asigna un código único.
// - Solicita atributos base (marca, modelo, fecha, etc.) y específicos (airbags).
// - Aplica polimorfismo al establecer precios usando un puntero a Vehiculo.
// - Pide confirmación antes de guardar.
void ingreso_sedan(){
    system("cls");
    Sedan objsdn;
    cout<<"-----------------------------------------------INGRESO VEHICULO TIPO SEDAN-----------------------------------------------"<<endl<<endl;
    objsdn.setCod_Vehiculo(siguienteCodigoVehiculo++); // código único
    objsdn.setMarca();
    objsdn.setModelo();
    objsdn.setFechaImporte();
    objsdn.setCilindraje();
    objsdn.setPotenciaMotor();
    objsdn.setColor();
    objsdn.setVelocidadMax();
    objsdn.setNumAirbags();

    Vehiculo *valsed = &objsdn; // polimorfismo para set de precios
    valsed -> setPrecioCompra();
    valsed -> setPrecioVenta();

    char respuesta;
    bool correcto = false;
    while (correcto == false){
        fflush(stdin);
        cout<<"estas seguro que estos son los datos que desea guardar?(s/n)";
        respuesta = getche();
        if (respuesta == 's' || respuesta == 'n' || respuesta == 'S' || respuesta == 'N'){
            correcto = true;
        }else{
            cout<<endl<<"ingrese una opcion valida";
        }
    }
    if (respuesta == 's' || respuesta == 'S'){
        datos_Sedan.push_back(objsdn);
        cout<<endl<<"se han guardado los datos del vehiculo con codigo: "<<objsdn.getCod_Vehiculo()<<endl<<endl;
        Datos_Automoviles.push_back(objsdn);
    }else{
        cout<<endl<<"no se han guardado los datos"<<endl;
    }
    pausa();
}

// Ingreso de SUV/Deportivo: proceso similar a ingreso_sedan.
// - SUV: además solicita capacidad de carga (setCapCarga()).
// - Deportivo: solicita aceleración y cambios (setAceleracion(), setCambios()).
void ingreso_SUV(){
    system("cls");
    SUV objsuv;
    cout<<"-----------------------------------------INGRESO VEHICULO TIPO SUV-----------------------------------------"<<endl<<endl;
    objsuv.setCod_Vehiculo(siguienteCodigoVehiculo++);
    objsuv.setMarca();
    objsuv.setModelo();
    objsuv.setFechaImporte();
    objsuv.setCilindraje();
    objsuv.setPotenciaMotor();
    objsuv.setColor();
    objsuv.setVelocidadMax();
    objsuv.setCapCarga();

    Vehiculo *suvven = &objsuv;
    suvven -> setPrecioCompra();
    suvven -> setPrecioVenta();

    char respuesta;
    bool correcto = false;
    while (correcto == false){
        fflush(stdin);
        cout<<"estas seguro que estos son los datos que desea guardar?(s/n)";
        respuesta = getche();
        if (respuesta == 's' || respuesta == 'n' || respuesta == 'S' || respuesta == 'N'){
            correcto = true;
        }else{
            cout<<endl<<"ingrese una opcion valida";
        }
    }
    if (respuesta == 's' || respuesta == 'S'){
        datos_suv.push_back(objsuv);
        cout<<endl<<"se han guardado los datos del vehiculo con codigo: "<<objsuv.getCod_Vehiculo()<<endl<<endl;
        Datos_Automoviles.push_back(objsuv);
    }else{
        cout<<endl<<"no se han guardado los datos"<<endl;
    }
    pausa();
}


// Funcion: ingreso_deportivo()
// PROPOSITO: Ingresa nuevo vehiculo tipo Deportivo al inventario
// ENTRADA: Lee del usuario (marca, modelo, cilindraje, potencia, color, velocidad, aceleracion, cambios)
// PROCESO: 1. Crea objeto Deportivo 2. Solicita datos 3. Calcula precios (+12% compra, +30% venta) 4. Pide confirmacion
// SALIDA: Vehiculo Deportivo agregado a vector datos_deportivo
void ingreso_deportivo(){
    system("cls");
    Deportivo objdpr;
    cout<<"------------------------------------------INGRESO VEHICULO TIPO DEPORTIVO------------------------------------------"<<endl<<endl;
    objdpr.setCod_Vehiculo(siguienteCodigoVehiculo++);
    objdpr.setMarca();
    objdpr.setModelo();
    objdpr.setFechaImporte();
    objdpr.setCilindraje();
    objdpr.setPotenciaMotor();
    objdpr.setColor();
    objdpr.setVelocidadMax();
    objdpr.setAceleracion();
    objdpr.setCambios();

    Vehiculo *depven = &objdpr;
    depven -> setPrecioCompra();
    depven -> setPrecioVenta();

    char respuesta;
    bool correcto = false;
    while (correcto == false){
        fflush(stdin);
        cout<<"estas seguro que estos son los datos que desea guardar?(s/n)";
        respuesta = getche();
        if (respuesta == 's' || respuesta == 'n' || respuesta == 'S' || respuesta == 'N'){
            correcto = true;
        }else{
            cout<<endl<<"ingrese una opcion valida";
        }
    }
    if (respuesta == 's' || respuesta == 'S'){
        datos_deportivo.push_back(objdpr);
        cout<<endl<<"se han guardado los datos del vehiculo con codigo: "<<objdpr.getCod_Vehiculo()<<endl<<endl;
        Datos_Automoviles.push_back(objdpr);
    }else{
        cout<<endl<<"no se han guardado los datos"<<endl;
    }
    pausa();
}

// Menú genérico: imprime opciones, valida rango y delega en funciones.
// - Se explica una sola vez; los demás menús siguen el mismo patrón.
void ingreso_vehiculo(){
    system("cls");
    cout<<"---------------------------INGRESO VEHICULO---------------------------"<<endl<<endl;
    int opc;
    do{
        cout<<"1. Ingreso De Vehiculo Tipo Sedan."<<endl;
        cout<<"2. Ingreso De Vehiculo Tipo SUV."<<endl;
        cout<<"3. Ingreso De Vehiculo Tipo Deportivo."<<endl;
        cout<<"4. Salir."<<endl;
        cout<<"ingrese una opcion: ";
        cin>>opc;
        if (opc > 4 || opc < 1){
            cout<<"La Opcion Digitada Es Invalida, Intente Nuevamente."<<endl;
        }else{
            switch(opc){
                case 1: ingreso_sedan(); break;
                case 2: ingreso_SUV(); break;
                case 3: ingreso_deportivo(); break;
                case 4: break;
            }
        }
    }while (opc != 4);
    pausa();
}

// Ingreso de cliente:
// - Código autoincremental (1 si es el primero, si no último+1).
// - Solicitud de datos y confirmación antes de guardar.
void ingreso_cliente(){
    system("cls");
    // Funcion: ingreso_cliente()
    // PROPOSITO: Ingresa nuevo cliente al sistema con validacion de documento
    // ENTRADA: Lee del usuario (nombre, apellido, documento de 10 digitos, fecha nacimiento)
    // PROCESO: 1. Valida documento (10 digitos) 2. Asigna codigo autoincremental 3. Solicita datos 4. Agrega a vector
    // SALIDA: Cliente registrado en Datos_Clientes
    cout<<"----------------------------INGRESO CLIENTE---------------------------"<<endl<<endl;
    Clientes obj;
    int codigo_cliente;
    if (Datos_Clientes.empty()){
        obj.setCod_Cliente(1);
    }else{
        Clientes ultimocliente = Datos_Clientes.back();
        codigo_cliente = ultimocliente.getCod_Cliente()+1;
        obj.setCod_Cliente(codigo_cliente);
    }
    obj.setNombre();
    obj.setApellido();
    obj.setNumDocumento();
    obj.setFechaNacimiento();
    char respuesta;
    bool correcto = false;
    while (correcto == false){
        fflush(stdin);
        cout<<"estas seguro que estos son los datos que desea guardar?(s/n)";
        respuesta = getche();
        if (respuesta == 's' || respuesta == 'n' || respuesta == 'S' || respuesta == 'N'){
            correcto = true;
        }else{
            cout<<endl<<"ingrese una opcion valida";
        }
    }
    if (respuesta == 's' || respuesta == 'S' ){
        Datos_Clientes.push_back(obj);
        cout<<endl<<"se han guardado los datos del cliente con codigo: "<<obj.getCod_Cliente()<<endl<<endl;
    }else{
        cout<<endl<<"no se han guardado los datos."<<endl;
    }
    pausa();
}

// Impresión de inventario por tipo:
// - Se muestra el patrón en imprimir_sedan; imprimir_suv/deportivo siguen el mismo flujo.

// Funcion: imprimir_sedan()
// PROPOSITO: Muestra lista completa de Sedanes disponibles en inventario
// ENTRADA: Ninguna
// PROCESO: Itera sobre vector datos_Sedan mostrando info de cada vehiculo
// SALIDA: Inventario formateado en pantalla

// Funcion: imprimir_sedan()
// PROPOSITO: Muestra lista completa de sedanes disponibles en inventario
// ENTRADA: Ninguna
// PROCESO: Itera sobre vector datos_Sedan mostrando informacion de cada vehiculo (precio compra y venta)
// SALIDA: Inventario de sedanes formateado en pantalla
void imprimir_sedan(){
    system("cls");
    if (datos_Sedan.empty()){
        cout<<"No Se Encuentran Vehiculos De Tipo Sedan En El Concesionario Actualmente."<<endl;
    }else{
        cout<<"--------------------------------------DATOS DE LOS VEHICULOS TIPO SEDAN--------------------------------------"<<endl<<endl;
        Sedan objimp;
        int n = datos_Sedan.size();
        for (int i = 0; i < n; i++){
            objimp = datos_Sedan.at(i);
            cout<<"-----------------------------------------------"<<endl<<endl;
            cout<<objimp.getInfo()<<endl;
            cout<<"Valor De Compra: "<<objimp.getPrecioCompra()<<endl;
            cout<<"Precio De Venta: "<<objimp.getPrecioVenta()<<endl;
        }
    }
    pausa();
}

// Funcion: imprimir_suv()
// PROPOSITO: Muestra lista completa de SUVs disponibles en inventario
// ENTRADA: Ninguna
// PROCESO: Itera sobre vector datos_suv mostrando info de cada vehiculo
// SALIDA: Inventario formateado en pantalla
void imprimir_suv(){
    system("cls");
    if (datos_suv.empty()){
        cout<<"No Se Encuentran Vehiculos De Tipo SUV En El Concesionario Actualmente."<<endl;
    }else{
        cout<<"---------------------------------------DATOS DE LOS VEHICULOS TIPO SUV---------------------------------------"<<endl<<endl;
        SUV objimp;
        int n = datos_suv.size();
        for (int i = 0; i < n; i++){
            objimp = datos_suv.at(i);
            cout<<"-----------------------------------------------"<<endl<<endl;
            cout<<objimp.getInfo()<<endl;
            cout<<"Valor De Compra: "<<objimp.getPrecioCompra()<<endl;
            cout<<"Precio De Venta: "<<objimp.getPrecioVenta()<<endl;
        }
    }
    pausa();
}

// Funcion: imprimir_deportivo()
// PROPOSITO: Muestra lista completa de vehiculos deportivos disponibles en inventario
// ENTRADA: Ninguna
// PROCESO: Itera sobre vector datos_deportivo mostrando info de cada vehiculo
// SALIDA: Inventario de deportivos formateado en pantalla
void imprimir_deportivo(){
    system("cls");
    if (datos_deportivo.empty()){
        cout<<"No Se Encuentran Vehiculos De Tipo Deportivo En El Concesionario Actualmente."<<endl;
    }else{
        cout<<"-----------------------------------DATOS DE LOS VEHICULOS TIPO DEPORTIVO------------------------------------"<<endl<<endl;
        Deportivo objimp;
        int n = datos_deportivo.size();
        for (int i = 0; i < n; i++){
            objimp = datos_deportivo.at(i);
            cout<<"-----------------------------------------------"<<endl<<endl;
            cout<<objimp.getInfo()<<endl;
            cout<<"Valor De Compra: "<<objimp.getPrecioCompra()<<endl;
            cout<<"Precio De Venta: "<<objimp.getPrecioVenta()<<endl;
        }
    }
    pausa();
}

// Submenú de impresión: delega según tipo seleccionado (mismo patrón de menú genérico).
void imprimir_Autos(){
    system("cls");
    cout<<"------------------------------------------DATOS DE LOS VEHICULOS------------------------------------------"<<endl<<endl;
    // Funcion: imprimir_Autos() - Menu de navegacion
    // PROPOSITO: Menu interactivo para mostrar inventario por tipo de vehiculo
    // ENTRADA: Seleccion del usuario (1: Sedan, 2: SUV, 3: Deportivo, 4: Salir)
    // PROCESO: Loop con switch que delega a funciones especializadas
    // SALIDA: Inventario mostrado segun tipo seleccionado
    int opc;
    do{
        cout<<"1. Datos Vehiculos Sedan"<<endl;
        cout<<"2. Datos Vehiculos SUV"<<endl;
        cout<<"3. Datos Vehiculos Deportivo"<<endl;
        cout<<"4. Salir"<<endl;
        cout<<"ingrese una opcion: ";
        cin>>opc;
        if (opc > 4 || opc < 1){
            cout<<"La Opcion Digitada Es Invalida, Intente Nuevamente."<<endl;
        }else{
            switch(opc){
                case 1: imprimir_sedan(); break;
                case 2: imprimir_suv(); break;
                case 3: imprimir_deportivo(); break;
                case 4: break;
            }
        }
    }while(opc != 4);
    pausa();
}

// Impresión de clientes registrados (recorrido simple del vector con salida formateada).
// Funcion: imprimir_cliente()
// PROPOSITO: Muestra lista completa de clientes registrados con todos sus datos
// ENTRADA: Ninguna
// PROCESO: Itera sobre vector Datos_Clientes mostrando info de cada cliente
// SALIDA: Lista de clientes formateada en pantalla
void imprimir_cliente(){
    system("cls");
    if (Datos_Clientes.empty()){
        cout<<"No Se Encuentran Datos De Clientes Ingresados Actualmente."<<endl;
    }else{
        cout<<"-------------------------------------DATOS CLIENTES-------------------------------------"<<endl<<endl;
        int n = Datos_Clientes.size();
        Clientes obj_2;
        for (int i = 0; i < n; i++){
            obj_2 = Datos_Clientes.at(i);
            cout<<"Codigo De Identificacion Del Cliente: "<<obj_2.getCod_Cliente()<<endl;
            cout<<"Nombre Del Cliente: "<<obj_2.getNombre()<<endl;
            cout<<"Apellido Del Cliente: "<<obj_2.getApellido()<<endl;
            cout<<"Numero De Documento Del Cliente: "<<obj_2.getNumDocumento()<<endl;
            cout<<"Fecha De Nacimiento Del Cliente: "<<obj_2.getFechaNacimiento()<<endl<<endl<<endl;
        }
    }
    pausa();
}

// Búsqueda de vehículos por código:
// - Recorre inventarios de los tres tipos y muestra el primero que coincida.
// - Usa un flag para reportar cuando no se encuentra.

// Funcion: buscar_automovil()
// PROPOSITO: Buscar un vehiculo especifico por codigo en inventarios (Sedan, SUV, Deportivo)
// ENTRADA: Codigo de vehiculo ingresado por usuario
// PROCESO: Recorre vectores de cada tipo de vehiculo buscando el codigo; muestra info completa si lo encuentra
// SALIDA: Muestra detalles del vehiculo (incluyendo precios) o mensaje de no encontrado
void buscar_automovil(){
    system("cls");

    int h = datos_Sedan.size();
    int j = datos_suv.size();
    int l = datos_deportivo.size();

    if (h == 0 && j == 0 && l == 0){
        cout<<"No Se Encuentran Vehiculos De Ningun Tipo Ingresados, Por Favor Ingrese Almenos Un Vehiculo Para Acceder A Esta Opcion."<<endl;
    }else{
    Sedan objsed;
        SUV objsuv;
        Deportivo objdep;
        int busqueda;
        bool encontrado = false;
        cout<<"--------------------------------------------------BUSCAR VEHICULOS--------------------------------------------------"<<endl<<endl;
        cout<<"Ingrese El Codigo Del Vehiculo Que Desea Buscar: ";
        cin>>busqueda;
        for (int se = 0; se < h; se++){
            objsed = datos_Sedan.at(se);
            if (busqueda == objsed.getCod_Vehiculo()){
                cout<<"-------------------Vehiculo Encontrado-------------------"<<endl;
                cout<<objsed.getInfo()<<endl;
                cout<<"Precio De Compra: "<<objsed.getPrecioCompra()<<endl;
                cout<<"Precio De Venta: "<<objsed.getPrecioVenta()<<endl;
                encontrado = true;
            }
        }
        for (int su = 0; su < j; su++){
            objsuv = datos_suv.at(su);
            if (busqueda == objsuv.getCod_Vehiculo()){
                cout<<"-------------------Vehiculo Encontrado-------------------"<<endl;
                cout<<objsuv.getInfo()<<endl;
                cout<<"Precio De Compra: "<<objsuv.getPrecioCompra()<<endl;
                cout<<"Precio De Venta: "<<objsuv.getPrecioVenta()<<endl;
                encontrado = true;
            }
        }
        for (int de = 0; de < l; de++){
            objdep = datos_deportivo.at(de);
            if (busqueda == objdep.getCod_Vehiculo()){
                cout<<"-------------------Vehiculo Encontrado-------------------"<<endl;
                cout<<objdep.getInfo()<<endl;
                cout<<"Precio De Compra: "<<objdep.getPrecioCompra()<<endl;
                cout<<"Precio De Venta: "<<objdep.getPrecioVenta()<<endl;
                encontrado = true;
            }
        }
        if (!encontrado){
            cout<<"El Codigo Que Desea Buscar No Se Ha Encontrado, Intente Con Otro."<<endl;
        }
    }
    pausa();
}

// Búsqueda de cliente por código (proceso similar al de vehículo, sobre Datos_Clientes).

// Funcion: buscar_cliente()
// PROPOSITO: Buscar un cliente especifico por codigo en inventario de clientes
// ENTRADA: Codigo de cliente ingresado por usuario
// PROCESO: Recorre vector Datos_Clientes buscando el codigo; muestra todos los datos del cliente si lo encuentra
// SALIDA: Muestra detalles del cliente (nombre, apellido, documento, fecha nacimiento) o sin resultado
void buscar_cliente(){
    system("cls");
    if (Datos_Clientes.empty()){
        cout<<"No Se Encuentran Datos De Ningun Cliente Que Se Haya Ingresado, Ingrese Al Menos Los Datos De 1 Cliente Para Acceder A Esta Opcion."<<endl;
    }else{
        cout<<"-------------------------------------BUSCAR CLIENTE-----------------------------------"<<endl<<endl;
        int buscar;
        Clientes obj_buscador;
        cout<<"ingresa el codigo del cliente que desea buscar: ";
        cin>>buscar;
        int n = Datos_Clientes.size();
        for (int i = 0; i < n; i++){
            obj_buscador = Datos_Clientes.at(i);
            if (buscar == obj_buscador.getCod_Cliente()){
                cout<<"Codigo De Identificacion Del Cliente: "<<obj_buscador.getCod_Cliente()<<endl;
                cout<<"Nombre Del Cliente: "<<obj_buscador.getNombre()<<endl;
                cout<<"Apellido Del Cliente: "<<obj_buscador.getApellido()<<endl;
                cout<<"Numero De Documento Del Cliente: "<<obj_buscador.getNumDocumento()<<endl;
                cout<<"Fecha De Nacimiento Del Cliente: "<<obj_buscador.getFechaNacimiento()<<endl;
            }
        }
    }
    pausa();
}

// Modificación de cliente:
// - Busca por código, pide nuevos datos y solicita confirmación antes de actualizar.

// Funcion: modifi_datos_cliente()
// PROPOSITO: Modificar datos de un cliente existente (nombre, apellido, documento, fecha nacimiento)
// ENTRADA: Codigo de cliente ingresado por usuario; nuevos valores capturados via setters
// PROCESO: Busca cliente por codigo en vector Datos_Clientes; solicita confirmacion (s/n) antes de guardar
// SALIDA: Si confirma, actualiza registro en vector; muestra mensaje de exito o cancela sin guardar
void modifi_datos_cliente(){
    system("cls");
    if (Datos_Clientes.empty()){
        cout<<"No Se Encuentran Datos De Ningun Cliente Que Se Haya Ingresado, Ingrese Al Menos Los Datos De 1 Cliente Para Acceder A Esta Opcion."<<endl;
    }else{
    int busqueda;
        Clientes obj_modifi;
        bool encontrado = false;
        cout<<"---------------------------------------MODIFICACION DATOS CLIENTE---------------------------------------"<<endl<<endl;
        cout<<"ingrese el codigo del cliente al que le desea cambiar los datos: ";
        cin>>busqueda;
        int n = Datos_Clientes.size();
        for (int i = 0; i < n; i++){
            obj_modifi = Datos_Clientes.at(i);
            if (busqueda == obj_modifi.getCod_Cliente()){
                encontrado = true;
                cout<<"ingrese los nuevos datos: "<<endl<<endl;
                obj_modifi.setNombre();
                obj_modifi.setApellido();
                obj_modifi.setNumDocumento();
                obj_modifi.setFechaNacimiento();
                char respuesta;
                bool correcto = false;
                while (correcto == false){
                    fflush(stdin);
                    cout<<"estas seguro que estos son los datos que desea guardar?(s/n)";
                    respuesta = getche();
                    if (respuesta == 's' || respuesta == 'n' || respuesta == 'S' || respuesta == 'N'){
                        correcto = true;
                    }else{
                        cout<<endl<<"ingrese una opcion valida";
                    }
                }
                if (respuesta == 's' || respuesta == 'S'){
                    Datos_Clientes[i] = obj_modifi;
                    cout<<endl<<"se han cambiado los datos exitosamente para el cliente con codigo"<<obj_modifi.getCod_Cliente()<<endl;
                }else{
                    cout<<endl<<"no se han guardado los cambios"<<endl;
                }
            }
        }
        if (!encontrado){
            cout<<"el codigo ingresado no se pudo encontrado, por favor intente con otro codigo"<<endl;
        }
    }
    pausa();
}

// Modificación de vehículos (por tipo):
// - Patrón (explicado en modifi_sedan): solicitar nuevos datos, aplicar precios (polimorfismo),
//   confirmar y actualizar preservando el código original.

// Funcion: modifi_sedan(int posicion)
// PROPOSITO: Modificar datos de un sedan especifico en posicion del vector (marca, modelo, precio, etc)
// ENTRADA: posicion (indice en vector datos_Sedan); nuevos valores via setters
// PROCESO: Crea objeto temporal Sedan, captura datos, aplica precios polimorficos, solicita confirmacion, actualiza en vector
// SALIDA: Actualiza sedan en datos_Sedan preservando codigo original, o cancela sin guardar
void modifi_sedan(int posicion){
    system("cls");
    cout<<"---------------------------------------MODIFICAR DATOS SEDAN---------------------------------------"<<endl<<endl;
    Sedan obj_modif;
    cout<<"-----------Ingrese Los Nuevo Datos-----------"<<endl;
    obj_modif.setMarca();
    obj_modif.setModelo();
    obj_modif.setFechaImporte();
    obj_modif.setCilindraje();
    obj_modif.setPotenciaMotor();
    obj_modif.setColor();
    obj_modif.setVelocidadMax();
    obj_modif.setNumAirbags();

    Vehiculo *valsed = &obj_modif; // polimorfismo para set de precios
    valsed -> setPrecioCompra();
    valsed -> setPrecioVenta();

    char respuesta;
    bool correcto = false;
    while (correcto == false){
        fflush(stdin);
        cout<<"estas seguro que estos son los datos que desea guardar?(s/n)";
        respuesta = getche();
        if (respuesta == 's' || respuesta == 'n' || respuesta == 'S' || respuesta == 'N'){
            correcto = true;
        }else{
            cout<<endl<<"ingrese una opcion valida";
        }
    }
    if (respuesta == 's' || respuesta == 'S'){
        obj_modif.setCod_Vehiculo(datos_Sedan[posicion].getCod_Vehiculo()); // preservar código original
        datos_Sedan[posicion] = obj_modif;
        cout<<endl<<"se han guardado los datos del vehiculo con codigo: "<<obj_modif.getCod_Vehiculo()<<endl<<endl;
    }else{
        cout<<endl<<"no se han guardado los datos"<<endl;
    }
    pausa();
}

// Funcion: modifi_suv(int posicion)
// PROPOSITO: Modificar datos de un SUV especifico en posicion del vector (marca, modelo, precio, etc)
// ENTRADA: posicion (indice en vector datos_suv); nuevos valores via setters
// PROCESO: Crea objeto temporal SUV, captura datos, aplica precios polimorficos, solicita confirmacion, actualiza en vector
// SALIDA: Actualiza SUV en datos_suv preservando codigo original, o cancela sin guardar
void modifi_suv(int posicion){
    system("cls");
    cout<<"---------------------------------------MODIFICAR DATOS SUV---------------------------------------"<<endl<<endl;
    SUV obj_modif;
    cout<<"-----------Ingrese Los Nuevo Datos-----------"<<endl;
    obj_modif.setMarca();
    obj_modif.setModelo();
    obj_modif.setFechaImporte();
    obj_modif.setCilindraje();
    obj_modif.setPotenciaMotor();
    obj_modif.setColor();
    obj_modif.setVelocidadMax();
    obj_modif.setCapCarga();

    Vehiculo *valsed = &obj_modif;
    valsed -> setPrecioCompra();
    valsed -> setPrecioVenta();

    char respuesta;
    bool correcto = false;
    while (correcto == false){
        fflush(stdin);
        cout<<"estas seguro que estos son los datos que desea guardar?(s/n)";
        respuesta = getche();
        if (respuesta == 's' || respuesta == 'n' || respuesta == 'S' || respuesta == 'N'){
            correcto = true;
        }else{
            cout<<endl<<"ingrese una opcion valida";
        }
    }
    if (respuesta == 's' || respuesta == 'S'){
        obj_modif.setCod_Vehiculo(datos_suv[posicion].getCod_Vehiculo());
        datos_suv[posicion] = obj_modif;
        cout<<endl<<"se han guardado los datos del vehiculo con codigo: "<<obj_modif.getCod_Vehiculo()<<endl<<endl;
    }else{
        cout<<endl<<"no se han guardado los datos"<<endl;
    }
    pausa();
}

// Funcion: modifi_deportivo(int posicion)
// PROPOSITO: Modificar datos de un vehiculo deportivo especifico en posicion del vector (marca, modelo, precio, etc)
// ENTRADA: posicion (indice en vector datos_deportivo); nuevos valores via setters
// PROCESO: Crea objeto temporal Deportivo, captura datos, aplica precios polimorficos, solicita confirmacion, actualiza en vector
// SALIDA: Actualiza deportivo en datos_deportivo preservando codigo original, o cancela sin guardar
void modifi_deportivo(int posicion){
    system("cls");
    cout<<"---------------------------------------MODIFICAR DATOS DEPORTIVO---------------------------------------"<<endl<<endl;
    Deportivo obj_modif;
    cout<<"-----------Ingrese Los Nuevo Datos-----------"<<endl;
    obj_modif.setMarca();
    obj_modif.setModelo();
    obj_modif.setFechaImporte();
    obj_modif.setCilindraje();
    obj_modif.setPotenciaMotor();
    obj_modif.setColor();
    obj_modif.setVelocidadMax();
    obj_modif.setAceleracion();
    obj_modif.setCambios();

    Vehiculo *valsed = &obj_modif;
    valsed -> setPrecioCompra();
    valsed -> setPrecioVenta();

    char respuesta;
    bool correcto = false;
    while (correcto == false){
        fflush(stdin);
        cout<<"estas seguro que estos son los datos que desea guardar?(s/n)";
        respuesta = getche();
        if (respuesta == 's' || respuesta == 'n' || respuesta == 'S' || respuesta == 'N'){
            correcto = true;
        }else{
            cout<<endl<<"ingrese una opcion valida";
        }
    }
    if (respuesta == 's' || respuesta == 'S'){
        obj_modif.setCod_Vehiculo(datos_deportivo[posicion].getCod_Vehiculo());
        datos_deportivo[posicion] = obj_modif;
        cout<<endl<<"se han guardado los datos del vehiculo con codigo: "<<obj_modif.getCod_Vehiculo()<<endl<<endl;
    }else{
        cout<<endl<<"no se han guardado los datos"<<endl;
    }
    pausa();
}

// Búsqueda y delegación de modificación según el tipo donde se halle el código.

// Funcion: modifi_datos_vehiculo()
// PROPOSITO: Buscar vehiculo por codigo en todos los inventarios y delegar a funcion de modificacion segun tipo
// ENTRADA: Codigo de vehiculo ingresado por usuario
// PROCESO: Recorre vectores de Sedan/SUV/Deportivo; si encuentra el codigo, invoca modifi_sedan/modifi_suv/modifi_deportivo
// SALIDA: Modifica el vehiculo encontrado o muestra mensaje de no encontrado
void modifi_datos_vehiculo(){
    system("cls");

    int h = datos_Sedan.size();
    int j = datos_suv.size();
    int l = datos_deportivo.size();

    if (h == 0 && j == 0 && l == 0){
        cout<<"No Hay Datos De Vehicuos Que Se Puedan Modificar."<<endl;
    }else{
        Sedan objsed;
        SUV objsuv;
        Deportivo objdep;
        int busqueda;
        bool encontrado = false;
        cout<<"--------------------------------------------------MODIFICAR DATOS DE LOS VEHICULOS--------------------------------------------------"<<endl<<endl;
        cout<<"Ingrese El Codigo Del Vehiculo Que Desea Buscar: ";
        cin>>busqueda;
        for (int se = 0; se < h; se++){
            objsed = datos_Sedan.at(se);
            if (busqueda == objsed.getCod_Vehiculo()){
                cout<<"-------------------Vehiculo Encontrado-------------------"<<endl;
                modifi_sedan(se);
                encontrado = true;
            }
        }
        for (int su = 0; su < j; su++){
            objsuv = datos_suv.at(su);
            if (busqueda == objsuv.getCod_Vehiculo()){
                cout<<"-------------------Vehiculo Encontrado-------------------"<<endl;
                modifi_suv(su);
                encontrado = true;
            }
        }
        for (int de = 0; de < l; de++){
            objdep = datos_deportivo.at(de);
            if (busqueda == objdep.getCod_Vehiculo()){
                cout<<"-------------------Vehiculo Encontrado-------------------"<<endl;
                modifi_deportivo(de);
                encontrado = true;
            }
        }
        if (!encontrado){
            cout<<"El Codigo Ingresado No Se Ha Encontrado, Intente Con Otro."<<endl;
        }
    }
    pausa();
}

// Validación de credenciales de administrador (comparación contra lo ingresado al inicio).
// Funcion: valida_admin()
// PROPOSITO: Valida credenciales de administrador contra datos ingresados en inicio
// ENTRADA: usuario y contraseña desde teclado
// PROCESO: 1. Lee usuario y contraseña 2. Compara con objadmin 3. Retorna true si coincide
// SALIDA: true si credenciales son correctas, false si no
bool valida_admin(){
    system("cls");
    string usuario, contra;
    fflush(stdin);
    cout<<"ingrese el usuario del administrador: ";
    getline(cin, usuario);
    cout<<"ingrese la contraseña del administrador: ";
    getline(cin, contra);
    pausa();
    if (usuario == objadmin.getUsuario() && contra == objadmin.getContrasena()){
        return true;
    }else{
        return false;
    }
}

// Funcion: valida_vendedor()
// PROPOSITO: Valida credenciales de vendedor contra registro en vector Datos_Vendedores
// ENTRADA: usuario y contraseña desde teclado
// PROCESO: 1. Lee credenciales 2. Itera vector buscando coincidencia 3. Retorna true si encuentra
// SALIDA: true si vendedor existe y credenciales son correctas, false si no
bool valida_vendedor(){
    system("cls");
    Vendedor objval;
    string usuario, contra;
    fflush(stdin);
    cout<<"ingrese el usuario del Vendedor: ";
    getline(cin, usuario);
    cout<<"ingrese la contraseña del Vendedor: ";
    getline(cin, contra);
    pausa();
    int n = Datos_Vendedores.size();
    for (int i = 0; i < n; i++){
        objval = Datos_Vendedores.at(i);
        if (usuario == objval.getUsuario() && contra == objval.getContrasena()){
            cout<<"Bienvenido Usuario "<<objval.getNombre()<<" "<<objval.getApellido()<<" con edad de "<<objval.getEdad()<<endl;
            return true;
        }
    }
    return false;
}

// Funcion: valida_financiero()
// PROPOSITO: Valida credenciales de auxiliar financiero contra registro en vector datos_financieros
// ENTRADA: usuario y contraseña desde teclado
// PROCESO: 1. Lee credenciales 2. Itera vector buscando coincidencia 3. Retorna true si encuentra
// SALIDA: true si auxiliar existe y credenciales son correctas, false si no
bool valida_financiero(){
    system("cls");
    Financiero objval;
    string usuario, contra;
    fflush(stdin);
    cout<<"ingrese el usuario del Auxiliar Financiero: ";
    getline(cin, usuario);
    cout<<"ingrese la contraseña del Auxiliar Financiero: ";
    getline(cin, contra);
    pausa();
    int n = datos_financieros.size();
    for (int i = 0; i < n; i++){
        objval = datos_financieros.at(i);
        if (usuario == objval.getUsuario() && contra == objval.getContrasena()){
            cout<<"Bienvenido Usuario "<<objval.getNombre()<<" "<<objval.getApellido()<<" con edad de "<<objval.getEdad()<<endl;
            return true;
        }
    }
    return false;
}

// Proceso de venta (explicado en venta_sedan):
// - Muestra inventario del tipo.
// - Pide código, valida existencia y calcula ganancias del objeto.
// - Mueve el vehículo a vendidos y lo retira del inventario, sumando al total global.

// Funcion: venta_sedan()
// PROPOSITO: Procesa venta de Sedan: busca por codigo, calcula ganancia, actualiza inventarios
// ENTRADA: Codigo de Sedan a vender (desde teclado)
// PROCESO: 1. Muestra inventario 2. Pide codigo 3. Valida existencia 4. Calcula ganancia 5. Mueve a vendidos
// SALIDA: Sedan removido de datos_Sedan, agregado a Sedan_vendidos, ganancias actualizadas
void venta_sedan(){
    system("cls");
    cout<<"------------------------------------------VENTA VEHICULO TIPO SEDAN------------------------------------------"<<endl<<endl;
    Sedan objvent;
    int n = datos_Sedan.size();
    for (int i = 0; i < n; i ++){
        objvent = datos_Sedan.at(i);
        cout<<"---------------------------------------"<<endl<<endl;
        cout<<"Codigo = "<<objvent.getCod_Vehiculo()<<"\nMarca = "<<objvent.getMarca()<<"\nModelo = "<<objvent.getModelo()<<"\nPrecio = "<<objvent.getPrecioVenta()<<endl;
    }
    int compra;
    int posicion;
    bool existe = false;
    cout<<"Ingrese El Codigo Del Vehiculo Que Desea Comprar: ";
    cin>>compra;
    for (int k = 0; k < n; k++){
        objvent = datos_Sedan.at(k);
        if (compra == objvent.getCod_Vehiculo()){
            existe = true;
            posicion = k;
            break;
        }
    }
    if (!existe){
        cout<<"El Codigo Ingresado Es Invalido, No Se Encuentra."<<endl;
    }else{
        cout<<"se ha comprado el vehiculo "<<datos_Sedan[posicion].getMarca()<<"  "<<datos_Sedan[posicion].getModelo()<<" a un precio de "<<datos_Sedan[posicion].getPrecioVenta()<<endl;
        Sedan *objgan = &datos_Sedan[posicion];
        objgan -> setGanancias(datos_Sedan[posicion].getPrecioCompra(), datos_Sedan[posicion].getPrecioVenta());
        Sedan_vendidos.push_back(datos_Sedan[posicion]);
        ganancias += datos_Sedan[posicion].getGanancias();
        datos_Sedan.erase(datos_Sedan.begin() + posicion);
    }
    pausa();
}

// venta_suv y venta_deportivo: proceso similar al de venta_sedan (se cambia el tipo).
void venta_suv(){
    system("cls");
    // Funcion: venta_suv() - Procesa venta de SUV con misma logica que Sedan
    // PROPOSITO: Procesa venta de SUV: busca por codigo, calcula ganancia, actualiza inventarios
    // ENTRADA: Codigo de SUV a vender (desde teclado)
    // PROCESO: Muestra inventario, pide codigo, valida existencia, calcula ganancia, mueve a vendidos
    // SALIDA: SUV removido de datos_suv, agregado a suv_vendidos, ganancias actualizadas
    cout<<"------------------------------------------VENTA VEHICULO TIPO SUV------------------------------------------"<<endl<<endl;
    SUV objvent;
    int n = datos_suv.size();
    for (int i = 0; i < n; i ++){
        objvent = datos_suv.at(i);
        cout<<"---------------------------------------"<<endl<<endl;
        cout<<"Codigo = "<<objvent.getCod_Vehiculo()<<"\nMarca = "<<objvent.getMarca()<<"\nModelo = "<<objvent.getModelo()<<"\nPrecio = "<<objvent.getPrecioVenta()<<endl;
    }
    int compra;
    int posicion;
    bool existe = false;
    cout<<"Ingrese El Codigo Del Vehiculo Que Desea Comprar: ";
    cin>>compra;
    for (int k = 0; k < n; k++){
        objvent = datos_suv.at(k);
        if (compra == objvent.getCod_Vehiculo()){
            existe = true;
            posicion = k;
            break;
        }
    }
    if (!existe){
        cout<<"El Codigo Ingresado Es Invalido, No Se Encuentra."<<endl;
    }else{
        cout<<"se ha comprado el vehiculo "<<datos_suv[posicion].getMarca()<<"  "<<datos_suv[posicion].getModelo()<<" a un precio de "<<datos_suv[posicion].getPrecioVenta()<<endl;
        SUV *objgan = &datos_suv[posicion];
        objgan -> setGanancias(datos_suv[posicion].getPrecioCompra(), datos_suv[posicion].getPrecioVenta());
        suv_vendidos.push_back(datos_suv[posicion]);
        ganancias += datos_suv[posicion].getGanancias();
        datos_suv.erase(datos_suv.begin() + posicion);
    }
    pausa();
}

// Funcion: venta_deportivo() - Procesa venta de Deportivo con misma logica que Sedan y SUV
// PROPOSITO: Procesa venta de Deportivo: busca por codigo, calcula ganancia, actualiza inventarios
// ENTRADA: Codigo de Deportivo a vender (desde teclado)
// PROCESO: Muestra inventario, pide codigo, valida existencia, calcula ganancia, mueve a vendidos
// SALIDA: Deportivo removido de datos_deportivo, agregado a deportivo_vendidos, ganancias actualizadas
void venta_deportivo(){
    system("cls");
    cout<<"------------------------------------------VENTA VEHICULO TIPO DEPORTIVO------------------------------------------"<<endl<<endl;
    Deportivo objvent;
    int n = datos_deportivo.size();
    for (int i = 0; i < n; i ++){
        objvent = datos_deportivo.at(i);
        cout<<"---------------------------------------"<<endl<<endl;
        cout<<"Codigo = "<<objvent.getCod_Vehiculo()<<"\nMarca = "<<objvent.getMarca()<<"\nModelo = "<<objvent.getModelo()<<"\nPrecio = "<<objvent.getPrecioVenta()<<endl;
    }
    int compra;
    int posicion;
    bool existe = false;
    cout<<"Ingrese El Codigo Del Vehiculo Que Desea Comprar: ";
    cin>>compra;
    for (int k = 0; k < n; k++){
        objvent = datos_deportivo.at(k);
        if (compra == objvent.getCod_Vehiculo()){
            existe = true;
            posicion = k;
            break;
        }
    }
    if (!existe){
        cout<<"El Codigo Ingresado Es Invalido, No Se Encuentra."<<endl;
    }else{
        cout<<"se ha comprado el vehiculo "<<datos_deportivo[posicion].getMarca()<<"  "<<datos_deportivo[posicion].getModelo()<<" a un precio de "<<datos_deportivo[posicion].getPrecioVenta()<<endl;
        Deportivo *objgan = &datos_deportivo[posicion];
        objgan -> setGanancias(datos_deportivo[posicion].getPrecioCompra(), datos_deportivo[posicion].getPrecioVenta());
        deportivo_vendidos.push_back(datos_deportivo[posicion]);
        ganancias += datos_deportivo[posicion].getGanancias();
        datos_deportivo.erase(datos_deportivo.begin() + posicion);
    }
    pausa();
}

// Funcion: venta_vehiculo()
// PROPOSITO: Permitir venta de vehiculo a un cliente; verifica cliente existe, luego presenta menu de tipos de vehiculo
// ENTRADA: Codigo de cliente para asignar venta; delegacion a venta_sedan/venta_suv/venta_deportivo segun seleccion
// PROCESO: Valida existencia de cliente; muestra menu de 3 tipos; invoca funcion de venta especifica del tipo
// SALIDA: Procesa venta completa (resta del inventario, agrega ganancias, registra vehiculo vendido)
void venta_vehiculo(){
    system("cls");
    if (datos_suv.empty() && datos_Sedan.empty() && datos_deportivo.empty()){
        cout<<"No Hay Vehiculos Ingresados, Para Poder Vender Un Vehiculo Se Debe Ingresar Al Menos Un Vehiculo Para La Venta"<<endl;
    }else{
        if (Datos_Clientes.empty()){
            cout<<"no hay datos de clientes ingresados por el momento, no se puede realizar alguna venta"<<endl;
        }else{
            int cod_ven_cliente;
            bool encontrado = false;
            Clientes busc;
            int n = Datos_Clientes.size();
            cout<<"ingrese el codigo del cliente al que le va a vender: ";
            cin>>cod_ven_cliente;
            for (int i = 0; i < n; i++){
                busc = Datos_Clientes.at(i);
                if (cod_ven_cliente == busc.getCod_Cliente()){
                    encontrado = true;
                    int opc;
                    do{
                        cout<<"1. Vender Vehiculo Tipo Sedan."<<endl;
                        cout<<"2. Vender Vehiculo Tipo SUV."<<endl;
                        cout<<"3. Vender Vehiculo Tipo Deportivo."<<endl;
                        cout<<"4. Salir"<<endl;
                        cout<<"Ingrese Una Opcion: ";
                        cin>>opc;
                        if (opc > 4 || opc < 1){
                            cout<<"La Opcion Ingresada Es Invalida, Intente Nuevamente."<<endl<<endl;
                        }else{
                            switch(opc){
                                case 1: venta_sedan(); break;
                                case 2: venta_suv(); break;
                                case 3: venta_deportivo(); break;
                                case 4: break;
                            }
                        }
                    }while (opc != 4);
                }
            }
            if (!encontrado){
                cout<<"el codigo del cliente no se ha podido encontrar"<<endl;
            }
        }
    }
    pausa();
}

// Reporte de ventas por tipo:
// - Se muestra el patrón en datos_venta_sedan; los otros tipos siguen el mismo flujo.
// Funcion: datos_venta_sedan()
// PROPOSITO: Mostrar reporte de todos los sedanes vendidos con detalles de precio y ganancias
// ENTRADA: Ninguna
// PROCESO: Itera sobre vector Sedan_vendidos mostrando info de cada sedan vendido
// SALIDA: Reporte formateado en pantalla con info de vehiculos y ganancias por venta
void datos_venta_sedan(){
    system("cls");
    if (Sedan_vendidos.empty()){
        cout<<"No Se Ha Vendido Ningun Vehiculo De Tipo Sedan"<<endl;
    }else{
        cout<<"--------------------------------------DATOS DE LOS VEHICULOS VENDIDOS DE TIPO SEDAN--------------------------------------"<<endl<<endl;
        Sedan objimp;
        int n = Sedan_vendidos.size();
        for (int i = 0; i < n; i++){
            objimp = Sedan_vendidos.at(i);
            cout<<"-------------------------------------------------"<<endl<<endl;
            cout<<objimp.getInfo()<<endl;
            cout<<"Valor De Compra: "<<objimp.getPrecioCompra()<<endl;
            cout<<"Precio De Venta: "<<objimp.getPrecioVenta()<<endl;
            cout<<"Ganancias Obtenidas Por La Venta = "<<objimp.getGanancias()<<endl;
        }
    }
    pausa();
}

// Funcion: datos_venta_suv()
// PROPOSITO: Mostrar reporte de todos los SUVs vendidos con detalles de precio y ganancias
// ENTRADA: Ninguna
// PROCESO: Itera sobre vector suv_vendidos mostrando info de cada SUV vendido
// SALIDA: Reporte formateado en pantalla con info de vehiculos y ganancias por venta
void datos_venta_suv(){
    system("cls");
    if (suv_vendidos.empty()){
        cout<<"No Se Han Vendido Vehiculo Tipo SUV"<<endl;
    }else{
        cout<<"--------------------------------------DATOS DE LOS VEHICULOS VENDIDOS DE TIPO SUV--------------------------------------"<<endl<<endl;
        SUV objimp;
        int n = suv_vendidos.size();
        for (int i = 0; i < n; i++){
            objimp = suv_vendidos.at(i);
            cout<<"-------------------------------------------------"<<endl<<endl;
            cout<<objimp.getInfo()<<endl;
            cout<<"Valor De Compra: "<<objimp.getPrecioCompra()<<endl;
            cout<<"Precio De Venta: "<<objimp.getPrecioVenta()<<endl;
            cout<<"Ganancias Obtenidas Por La Venta = "<<objimp.getGanancias()<<endl;
        }
    }
    pausa();
}

// Funcion: datos_venta_deportivo()
// PROPOSITO: Mostrar reporte de todos los vehiculos deportivos vendidos con detalles de precio y ganancias
// ENTRADA: Ninguna
// PROCESO: Itera sobre vector deportivo_vendidos mostrando info de cada deportivo vendido
// SALIDA: Reporte formateado en pantalla con info de vehiculos y ganancias por venta
void datos_venta_deportivo(){
    system("cls");
    if (deportivo_vendidos.empty()){
        cout<<"No Se Han Vendido Ningun Vehiculo De Tipo Deportivo."<<endl;
    }else{
        cout<<"--------------------------------------DATOS DE LOS VEHICULOS VENDIDOS DE TIPO DEPORTIVO--------------------------------------"<<endl<<endl;
        Deportivo objimp;
        int n = deportivo_vendidos.size();
        for (int i = 0; i < n; i++){
            objimp = deportivo_vendidos.at(i);
            cout<<"-------------------------------------------------"<<endl<<endl;
            cout<<objimp.getInfo()<<endl;
            cout<<"Valor De Compra: "<<objimp.getPrecioCompra()<<endl;
            cout<<"Precio De Venta: "<<objimp.getPrecioVenta()<<endl;
            cout<<"Ganancias Obtenidas Por La Venta = "<<objimp.getGanancias()<<endl;
        }
    }
    pausa();
}

// Funcion: vehiculos_vendidos_datos()
// PROPOSITO: Menu selector para mostrar reporte de vehiculos vendidos por tipo (Sedan/SUV/Deportivo)
// ENTRADA: Opcion del usuario (1-4) seleccionada en menu iterativo
// PROCESO: Presenta menu con 3 opciones de tipos; delegacion a datos_venta_sedan/suv/deportivo segun seleccion
// SALIDA: Muestra reporte de ventas del tipo elegido o retorna sin hacer nada
void vehiculos_vendidos_datos(){
    system("cls");
    if (Sedan_vendidos.empty() && suv_vendidos.empty() && deportivo_vendidos.empty()){
        cout<<"No Se Ha Vendido Ningun Vehiculo"<<endl;
    }else{
        int opc;
        do{
            cout<<"1. Vehiculos Vendidos De Tipo Sedan"<<endl;
            cout<<"2. Vehiculos Vendidos De Tipo SUV"<<endl;
            cout<<"3. Vehiculos Vendidos De Tipo Deportivo"<<endl;
            cout<<"4. Salir"<<endl;
            cout<<"Ingrese Una Opcion: ";
            cin>>opc;
            if (opc > 4 || opc < 1){
                cout<<"El Valor Ingresado Es Invalido, Pruebe Nuevamente."<<endl;
            }else{
                switch(opc){
                    case 1: datos_venta_sedan(); break;
                    case 2: datos_venta_suv(); break;
                    case 3: datos_venta_deportivo(); break;
                    case 4: break;
                }
            }
        }while (opc != 4);
    }
    pausa();
}

// Menú de finanzas: listados de ventas, inventario y ganancias acumuladas.

// =====================================================================================
// MENUS ADMINISTRATIVOS Y NAVEGACION DEL USUARIO
// =====================================================================================

// Funcion: menu_finanzas()
// PROPOSITO: Menu para auxiliares financieros - consulta ganancias y reportes de ventas
// ENTRADA: Seleccion de usuario (1: Reportes, 2: Ganancias, 3: Salir)
// PROCESO: Autenticacion + menu interactivo delegando a funciones
// SALIDA: Reportes mostrados segun seleccion
void menu_finanzas(){
    system("cls");
    if (datos_financieros.empty()){
        cout<<"No Hay Auxiliares Financieros Registrados Por El Momento, Acceda A Esta Opcion Cuando Se Ingrese Un Auxiliar Financiero"<<endl<<endl;
    }else{
        if (valida_financiero()){
            cout<<"---------------------------------------------MENU FINANZAS---------------------------------------------"<<endl<<endl;
            int opc;
            do{
                cout<<"1. Visualizar Cantidad De Vehiculos Vendidos."<<endl;
                cout<<"2. Visualizar Cantidad De Vehiculos Disponibles."<<endl;
                cout<<"3. Visualizar Ganancias Totales."<<endl;
                cout<<"4. Salir"<<endl;
                cout<<"ingrese una opcion del 1 al 4: ";
                cin>>opc;
                if (opc < 1 || opc > 4){
                    cout<<"el valor ingresado es incorrecto, intente nuevamente"<<endl;
                }else{
                    switch(opc){
                        case 1: vehiculos_vendidos_datos();break;
                        case 2: imprimir_Autos();break;
                        case 3: cout<<"Las Ganancias Totales Obtenidas Hasta El Momentos Son De: "<<ganancias<<endl<<endl; break;
                        case 4: break;
                    }
                }
            }while (opc != 4);
        }else{
            cout<<"el usuario o contraseña ingresadas son invalidas, intente nuevamente."<<endl;
        }
    }
    pausa();
}

// Funcion: Ingreso()
// PROPOSITO: Menu para administrador - ingresa datos iniciales (admin, vendedores, financieros, vehiculos, clientes)
// ENTRADA: Seleccion de usuario (1-4: Ingresar, 5: Salir)
// PROCESO: Loop con switch que delega a funciones especializadas
// SALIDA: Datos registrados en los vectores globales
void Ingreso(){
    system("cls");
    int opc;
    do{
        cout<<"-------------------------------------------INGRESO DE DATOS-------------------------------------------"<<endl<<endl;
        cout<<"1. Ingreso Vehiculo. "<<endl;
        cout<<"2. Ingreso Cliente. "<<endl;
        cout<<"3. Ingreso Vendedor. "<<endl;
        cout<<"4. Ingreso Auxiliar Financiero."<<endl;
        cout<<"5. Salir"<<endl;
        cout<<"Ingrese Una Opcion: ";
        cin>>opc;
        if (opc > 5 || opc < 1){
            cout<<"La Opcion Ingresada Es Invalida."<<endl;
        }else{
            switch(opc){
                case 1: ingreso_vehiculo(); break;
                case 2: ingreso_cliente(); break;
                case 3: ingreso_vendedor(); break;
                case 4: ingreso_financiero(); break;
                case 5: break;
            }
        }
    }while(opc != 5);
    pausa();
}

// Funcion: Imprimir()
// PROPOSITO: Menu para administrador - imprime inventarios y clientes registrados
// ENTRADA: Seleccion de usuario (1: Vehiculos, 2: Clientes, 3: Salir)
// PROCESO: Delega a funciones especializadas de impresion
// SALIDA: Datos mostrados en pantalla segun seleccion
void Imprimir(){
    system("cls");
    int opc;
    do{
        cout<<"-------------------------------------------IMPRESION DE DATOS-------------------------------------------"<<endl<<endl;
        cout<<"1. Imprimir Vehiculos. "<<endl;
        cout<<"2. Imprimir Clientes. "<<endl;
        cout<<"3. Imprimir Vendedores. "<<endl;
        cout<<"4. Imprimir Auxiliares Financieros."<<endl;
        cout<<"5. Salir"<<endl;
        cout<<"Ingrese Una Opcion: ";
        cin>>opc;
        if (opc > 5 || opc < 1){
            cout<<"La Opcion Ingresada Es Invalida."<<endl;
        }else{
            switch(opc){
                case 1: imprimir_Autos(); break;
                case 2: imprimir_cliente(); break;
                case 3: imprimir_vendedores(); break;
                case 4: imprimir_financieros(); break;
                case 5: break;
            }
        }
    }while(opc != 5);
    pausa();
}

// Funcion: modificar_datos()
// PROPOSITO: Menu para administrador - modifica datos existentes (vendedores, financieros, vehiculos, clientes)
// ENTRADA: Seleccion de usuario (1-4: Modificar, 5: Salir)
// PROCESO: Delega a funciones especializadas de modificacion
// SALIDA: Datos actualizados en los vectores globales
void modificar_datos(){
    system("cls");
    int opc;
    do{
        cout<<"-------------------------------------------MODIFICAR DE DATOS-------------------------------------------"<<endl<<endl;
        cout<<"1. Modificar Vehiculo. "<<endl;
        cout<<"2. Modificar Cliente. "<<endl;
        cout<<"3. Modificar Vendedor. "<<endl;
        cout<<"4. Modificar Auxiliar Financiero."<<endl;
        cout<<"5. Salir"<<endl;
        cout<<"Ingrese Una Opcion: ";
        cin>>opc;
        if (opc > 5 || opc < 1){
            cout<<"La Opcion Ingresada Es Invalida."<<endl;
        }else{
            switch(opc){
                case 1: modifi_datos_vehiculo(); break;
                case 2: modifi_datos_cliente(); break;
                case 3: modifi_vendedor(); break;
                case 4: modifi_financiero(); break;
                case 5: break;
            }
        }
    }while(opc != 5);
    pausa();
}

// Funcion: Buscar_datos()
// PROPOSITO: Menu para administrador - busca y muestra datos detallados (vehiculos, clientes, empleados)
// ENTRADA: Seleccion de usuario (1-3: Buscar, 4: Salir)
// PROCESO: Delega a funciones especializadas de busqueda
// SALIDA: Datos encontrados mostrados en pantalla
void Buscar_datos(){
    system("cls");
    int opc;
    do{
        cout<<"-------------------------------------------BUSCAR DE DATOS-------------------------------------------"<<endl<<endl;
        cout<<"1. Buscar Vehiculo. "<<endl;
        cout<<"2. Buscar Cliente. "<<endl;
        cout<<"3. Buscar Vendedor. "<<endl;
        cout<<"4. Buscar Auxiliar Financiero."<<endl;
        cout<<"5. Salir"<<endl;
        cout<<"Ingrese Una Opcion: ";
        cin>>opc;
        if (opc > 5 || opc < 1){
            cout<<"La Opcion Ingresada Es Invalida."<<endl;
        }else{
            switch(opc){
                case 1: buscar_automovil(); break;
                case 2: buscar_cliente(); break;
                case 3: buscar_vendedor(); break;
                case 4: buscar_financiero(); break;
                case 5: break;
            }
        }
    }while(opc != 5);
    pausa();
}

// Menú de administrador: CRUD de vehículos y clientes, y búsquedas.
// Funcion: menu_admin()
// PROPOSITO: Menu principal del administrador - acceso a CRUD completo del sistema
// ENTRADA: Credenciales de admin (validadas por valida_admin)
// PROCESO: Autenticacion + loop con switch a 4 operaciones principales
// SALIDA: Menu interactivo del administrador
void menu_admin(){
    system("cls");
    if (valida_admin()){
        cout<<"Bienvenido "<<objadmin.getNombre()<<" "<<objadmin.getApellido()<<" Con Una Edad De: "<<objadmin.getEdad()<<endl;
        int opc_admin;
        do{
            cout<<"-----------------------------------MENU ADMINISTRADOR-----------------------------------"<<endl<<endl;
            cout<<"1. Ingreso."<<endl;
            cout<<"2. Impresion De Datos."<<endl;
            cout<<"3. Modificar Datos."<<endl;
            cout<<"4. Buscar Datos. "<<endl;
            cout<<"5. Regresar."<<endl;
            cout<<"ingrese una opcion del 1 al 5: ";
            cin>>opc_admin;
            if (opc_admin > 5 || opc_admin < 1){
                cout<<"la opcion digitada es invalida, intente nuevamente"<<endl;
            }else{
            switch(opc_admin){
                case 1: Ingreso(); break;
                case 2: Imprimir(); break;
                case 3: modificar_datos(); break;
                case 4: Buscar_datos(); break;
                case 5: break;
                }
            }
        }while(opc_admin != 5);
    }else{
        cout<<"los datos usuario o contraseña del administrador son erroneos,"<<endl;
    }
    pausa();
}

// Funcion: menu_vendedor()
// PROPOSITO: Presentar menu de opciones para vendedor: ingresar clientes, consultar autos/clientes, realizar ventas
// ENTRADA: Credenciales de vendedor validadas via valida_vendedor()
// PROCESO: Valida vendedor, muestra menu iterativo con 7 opciones, delega a funciones especificas (ingreso_cliente, imprimir_Autos, venta_vehiculo, etc)
// SALIDA: Modifica vectores de clientes/autos/ventas segun operacion seleccionada; retorna al menu principal
void menu_vendedor(){
    system("cls");
    if (Datos_Vendedores.empty()){
        cout<<"No Hay Vendedores Registrados Por El Momento, Acceda A Esta Opcion Cuando Se Ingrese Un Vendedor"<<endl<<endl;
    }else{
        if (valida_vendedor()){
            int opc_vend;
            do{
                cout<<"------------------------MENU VENDEDOR------------------------"<<endl<<endl;
                cout<<"1. Ingresar Un Cliente."<<endl;
                cout<<"2. Imprimir Datos Automoviles."<<endl;
                cout<<"3. Imprimir Datos Clientes."<<endl;
                cout<<"4. Buscar Datos Automoviles."<<endl;
                cout<<"5. Buscar Datos Cliente."<<endl;
                cout<<"6. Vender Automovil."<<endl;
                cout<<"7. Regresar."<<endl;
                cout<<"ingrese una opcion del 1 al 7: ";
                cin>>opc_vend;
                if (opc_vend > 7 || opc_vend < 1){
                    cout<<"la opcion digitada es invalida, intente nuevamente."<<endl<<endl;
                }else{
                    switch(opc_vend){
                        case 1: ingreso_cliente();break;
                        case 2: imprimir_Autos();break;
                        case 3: imprimir_cliente();break;
                        case 4: buscar_automovil();break;
                        case 5: buscar_cliente();break;
                        case 6: venta_vehiculo();break;
                        case 7: break;
                    }
                }
            }while (opc_vend != 7);
        }else{
            cout<<"el usuario o contraseña ingresadas son invalidas, intente nuevamente."<<endl;
        }
    }
    pausa();
}

// Funcion: menu()
// PROPOSITO: Menu principal de sistema que solicita credencial admin unica y permite seleccionar rol (Admin/Vendedor/Financiero)
// ENTRADA: Ejecuta ingreso_administrador() para capturar credenciales unicas del sistema
// PROCESO: Valida credencial admin una sola vez, luego presenta menu iterativo con 4 roles; delega a menu especifico segun seleccion
// SALIDA: Controla flujo del programa; invoca menu_admin(), menu_vendedor(), o menu_finanzas() segun rol elegido
void menu(){
    system("cls");
    int opc;
    ingreso_administrador();
    system("cls");
    cout<<"----------------------------------------------MENU----------------------------------------------"<<endl<<endl;
    do{
        cout<<"1. Ingreso Como Administrador."<<endl;
        cout<<"2. Ingreso Como Vendedor."<<endl;
        cout<<"3. Ingreso Como Auxiliar De Finanzas."<<endl;
        cout<<"4. Salir."<<endl;
        cout<<"ingrese una opcion del 1 al 4: ";
        cin>>opc;
        if (opc > 4 || opc < 1){
            cout<<"la opcion digitada es invalida, pruebe nuevamente. "<<endl;
        }else{
            switch (opc){
                case 1: menu_admin();break;
                case 2: menu_vendedor();break;
                case 3: menu_finanzas();break;
                case 4: break;
            }
        }
    }while (opc != 4);
    pausa();
}

// Funcion: main()
// PROPOSITO: Punto de entrada del programa; inicia el sistema de gestion del concesionario
// ENTRADA: Ninguna (punto de inicio del programa)
// PROCESO: Invoca menu() para iniciar el flujo completo del sistema; retorna 0 al terminar
// SALIDA: Termina la ejecucion del programa con codigo de retorno 0 (exito)
int main(){
    menu();
    return 0;
}

