ACT 3.2 - HASH TABLES

1. INSTRUCCIONES PARA COMPILAR Y EJECUTAR

Asegurate de que el archivo Students.csv (con las 28 matriculas sin encabezado) se encuentre en el mismo directorio que los archivos fuente (main.cpp, HashFunctions.h, TablaEncadenamiento.h, TablaSondeoLineal.h).

Comandos para compilar y ejecutar en terminal:
g++ -std=c++17 -O2 main.cpp -o hash_tables
./hash_tables

Al ejecutarse, el programa mostrara los resultados en pantalla, generara los archivos encadenamiento.out y sondeo.out, e imprimira al final los datos de la tabla comparativa de funciones hash.

2. PREDICCIONES

* Prediccion Paso 1: ¿Cual tendra peor promedio de busqueda con m = 31?
  Prediccion: El sondeo lineal tendra un peor promedio de busqueda. Con n = 28 alumnos y m = 31 casillas, el factor de carga es alpha = 28 / 31 = 0.903. En direccionamiento abierto, cuando alpha supera 0.7 ocurre el agrupamiento primario (primary clustering): las colisiones forman bloques contiguos cada vez mas largos que obligan a recorrer elementos de otros indices hash, mientras que en encadenamiento cada casilla mantiene su lista aislada sin afectar a las casillas vecinas.

* Prediccion Paso 3: ¿Cuantas busquedas fallan en el modo sin lapidas?
  Prediccion: Fallaran las busquedas de aquellos alumnos inscritos que originalmente colisionaron y quedaron desplazados despues de alguna de las tres casillas dadas de baja (A01287161, A01287044, A00844802), siempre que no existiera una casilla vacia entre su hash original y su posicion final en el Paso 1. Al marcar las bajas directamente como VACIA, el algoritmo de busqueda corta el recorrido prematuramente al toparse con ese espacio vacio antes de alcanzar la matricula real.

* Prediccion Tabla Hash Polinomial base 31 con m = 31:
  Prediccion: Su desempeno con m = 31 sera muy deficiente (alta tasa de colisiones, muchas casillas vacias y listas/bloques muy largos).
  Explicacion: La funcion polinomial calcula h = (...((c_0 \* 31 + c_1) \* 31 + c_2)...) mod m. Cuando m = 31, la base del polinomio y el modulo son iguales (31 === 0 mod 31), por lo que todos los terminos anteriores multiplicados por 31 se anulan al aplicar el modulo. El indice resultante depende unicamente del codigo ASCII del ultimo caracter de la matricula modulo 31 (solo 10 posibles resultados correspondientes a los digitos '0' a '9').

3. DISENO DE FUNCION HASH PROPIA Y TABLA COMPARATIVA

Explicacion de la funcion propia (FNV-1a con mezcla de bits):
Para disenar mi funcion hash propia, elegi implementar el algoritmo FNV-1a (Fowler-Noll-Vo) por recomendacion de la IA, ya que es un metodo ampliamente conocido, rapido y estandar en la industria para dispersar cadenas de texto cortas. Dado que las matriculas comparten prefijos identicos o muy similares (como A008, A012, A017) y solo varian en los ultimos digitos, FNV-1a utiliza operaciones XOR combinadas con multiplicaciones por el numero primo 16777619 y un desplazamiento de bits final (h ^= h >> 16). Esto genera un efecto avalancha donde cambiar un solo digito altera por completo todos los bits del resultado antes de aplicar el modulo m, evitando agrupamientos por prefijos.

Tabla comparativa (sin bajas):

| Funcion | m | Vacias (Enc) | Vacias (Son) | Lista + Larga | Bloque + Largo | 
| ----- | ----- | ----- | ----- | ----- | ----- | 
| h(k) = numero mod m | 31 | 14 | 3 | 4 | 26 | 
| h(k) = numero mod m | 67 | 42 | 39 | 2 | 4 | 
| Polinomial base 31 (con A) | 31 | 21 | 3 | 7 | 28 | 
| Polinomial base 31 (con A) | 67 | 42 | 39 | 2 | 6 | 
| Propia (FNV-1a / Mezcla) | 31 | 10 | 3 | 3 | 25 | 
| Propia (FNV-1a / Mezcla) | 67 | 43 | 39 | 2 | 4 | 

 4. RESPUESTAS A LAS PREGUNTAS

 5. ¿Por que sin lapidas fallan busquedas de alumnos que si estan inscritos? ¿Por que en encadenamiento no pasa?
    En sondeo lineal, una casilla VACIA senala el fin de una cadena de colisiones. Si un elemento B colisiono con A y se almaceno en h(A)+1, y posteriormente borramos A dejando su casilla como VACIA, al buscar B el algoritmo inicia en h(B)=h(A), encuentra VACIA y concluye erroneamente que B no existe en la tabla. En encadenamiento esto no sucede porque cada cubeta contiene una lista ligada independiente; eliminar un nodo solo reenlaza los punteros de los nodos adyacentes sin interrumpir el acceso al resto.

 6. En el paso 3, buscar A01287161 (que se dio de baja) cuesta muchos sondeos. ¿Por que? ¿Que pasaria si hubiera cientos de bajas?
    Como la casilla esta marcada como BORRADA (lapida), la busqueda no puede detenerse ahi porque la clave buscada podria haber sido desplazada mas adelante debido a una colision previa. Por lo tanto, el algoritmo recorre todo el bloque contiguo de casillas OCUPADA y BORRADA hasta encontrar una VACIA. Si ocurrieran cientos de altas y bajas sin ejecutar un rehash, la tabla se saturaria de lapidas; el factor de carga efectivo (ocupadas + borradas) tenderia a 1, degradando busquedas e inserciones a tiempo O(m).

 7. ¿Que habria pasado en el paso 4 con A00846007 si insertar usara la primera lapida sin seguir buscando?
    A00846007 ya se encontraba inscrita en la tabla desde el Paso 1, pero tras las bajas del Paso 2 quedo una casilla BORRADA en su ruta de sondeo antes de su ubicacion real. Si insertar reutilizara la primera lapida sin continuar el recorrido hasta una casilla VACIA para verificar duplicados, habria insertado A00846007 por segunda vez, violando la unicidad de claves.

 8. Con alpha = 0.90, ¿cual metodo se degrada mas y por que? ¿Que cambia con m = 67?
    Se degrada considerablemente mas el sondeo lineal. En direccionamiento abierto, cuando alpha -> 1, el numero esperado de sondeos crece de forma no lineal (\~ 0.5 \* (1 + 1 / (1 - alpha)^2) para busquedas sin exito), consolidando casi toda la tabla en un unico bloque gigante (primary clustering), como se vio con los bloques de 25 a 28 elementos cuando m = 31. En encadenamiento, alpha = 0.90 implica que, en promedio, cada lista tiene menos de un elemento (0.9 nodos), conservando un rendimiento cercano a O(1). Al aplicar rehash a m = 67, el factor de carga disminuye a alpha = 28 / 67 = 0.418, eliminando las lapidas y reduciendo los bloques maximos a apenas 4 o 6 casillas.

 9. ¿Que hace buena o mala a una funcion hash para matriculas? Usa los datos de tu tabla.
    Una buena funcion hash para matriculas debe distribuir uniformemente las claves a pesar de compartir prefijos comunes (como A008 o A012) y evitar factores comunes con el tamano m de la tabla. Como muestran los datos de la tabla, la funcion polinomial base 31 con m = 31 es un ejemplo de una mala funcion para ese tamano porque la base es multiplo de m, concentrando las 28 matriculas en solo 10 cubetas (dejando 21 vacias), formando una lista de hasta 7 elementos y un bloque continuo de 28 en sondeo lineal (toda la tabla junta). Por el contrario, nuestra funcion propia FNV-1a con m = 31 logro la mejor dispersion de todas: dejo solo 10 casillas vacias en encadenamiento, redujo la lista mas larga a 3 elementos y bajo el bloque maximo en sondeo lineal a 25. Con m = 67, tanto h(k) mod m como FNV-1a igualaron el mejor rendimiento con listas de maximo 2 elementos y bloques de maximo 4.

10. DECLARACION DE USO DE IA

Para la realizacion de la Parte 2 de esta actividad se utilizo inteligencia artificial como apoyo para:

* Seleccionar el algoritmo FNV-1a como funcion hash propia, dado que es un estandar ampliamente conocido y eficiente para evitar colisiones por prefijos.

* Estructurar el proyecto de forma modular en archivos de cabecera (.h).

* Validar la logica de manejo de lapidas y modo sin lapidas en sondeo lineal.

* Automatizar la escritura de los archivos de salida (.out) y refinar la redaccion de este documento.