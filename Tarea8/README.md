# Tarea 8

En este trabajo se presentan tres funciones creadas con funciones intrinsic 
para posteriormente usarlo a modo de biblioteca con ctypes en python.

Las 3 funciones son: 
1. Suma de dos enteros de 128 bits - Función intrinsic: addcarry_u64
2. Resta de dos enteros de 128 bits - Función intrinsic: subborrow_u64
3. Multiplicación de dos enteros de 128 bits - Función intrinsic: mulx_u64

## Funcionamiento

La compilación del código en C se realizó con el siguiente comando:
```
gcc -shared -fPIC -march=native -o libtarea8.so tarea8.c
```
Posteriormente en el archivo `prueba.py` importamos ctypes donde llamamos 
a la biblioteca `libtarea8.so`

## Resultado 

El resultado al ejecutar el archivo de python corresponde al siguiente 
donde tomamos dos enteros de 128 bits y procedemos a hacer las 3 operaciones 

![Texto alternativo](Captura.png)

