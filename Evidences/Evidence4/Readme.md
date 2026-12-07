# Evidencia 4 - Sistema de Rutas en Europa (Grafos y Tablas Hash)

Aplicacion en C++ desarrollada para una agencia de viajes que calcula la ruta mas corta (menor distancia en km) y la ruta mas rapida (menor tiempo en formato h:mm) entre las principales ciudades de Europa en tren o en carro, a partir del archivo EuropeCities2026.csv.

## Enlace al video explicativo
[PENDIENTE: Pegar aqui el enlace al video de 3 a 5 minutos sin cortes]

## Estructura del proyecto
- `hashfunction.h`: Normalizacion de nombres UTF-8 (minusculas y sin acentos), funcion hash polinomial base 31 (Horner) y funcion hash por primer caracter para el experimento B.3.
- `TablaEncadenamiento.h`: Tabla hash con encadenamiento, tamano inicial m = 11, rehash automatico al primer primo >= 2m cuando alpha > 0.75 y reporte de estadisticas.
- `Heap.h`: Implementacion propia de monticulo binario utilizada tanto para ordenar alfabeticamente (Heap Sort) como para la cola de prioridad de Dijkstra.
- `Graph.h`: Grafo dirigido con lista de adyacencias, recorridos BFS y DFS en preorden, y algoritmo de Dijkstra con eliminacion perezosa y contadores.
- `CsvLoader.h`: Lectura, validacion de reglas y reporte de renglones descartados de `EuropeCities2026.csv`.
- `main.cpp`: Menu interactivo principal con validacion de entradas.
- `tests.cpp`: Pruebas unitarias sobre un grafo hecho a mano y ejecucion del experimento B.3.
- `EuropeCities2026.csv`: Archivo de datos de entrada.
- `output602-1.out`: Listado de ciudades en orden alfabetico.
- `output602-2.out`: Lista de adyacencias ordenada alfabeticamente.
- `output602-3.out`: Recorrido BFS desde la ciudad inicial seleccionada.
- `output602-4.out`: Recorrido DFS en preorden desde la ciudad inicial seleccionada.

## Instrucciones de compilacion y ejecucion

Asegurate de ubicarte en la carpeta `Evidences/Evidence4` donde se encuentran todos los archivos fuente y el archivo `EuropeCities2026.csv`.

### 1. Compilar y ejecutar la aplicacion principal
g++ -std=c++17 -O2 main.cpp -o app
./app

### 2. Compilar y ejecutar las pruebas unitarias y experimento B.3
g++ -std=c++17 -O2 tests.cpp -o tests
./tests

## Ciudad utilizada para los recorridos (output602-3.out y output602-4.out)
- Ciudad de inicio utilizada en la Opcion 3: `Madrid`

## Salidas de consola de las pruebas obligatorias (Opcion 4)

### Caso 1: Lisboa -> Helsinki (Ruta larga; comparacion de las cuatro respuestas)
```text
OPCION 4: RUTAS ENTRE DOS CIUDADES
Ciudad de origen: Lisboa
Ciudad de destino: Helsinki
Prediccion: La ruta mas corta y la mas rapida seran la misma? Sera mas rapido el tren o el carro?
Tu prediccion: "El tren sera mas rapido en rutas largas y la ruta mas corta puede diferir de la mas rapida"

Calculando rutas de Lisboa a Helsinki...

[TREN - MAS CORTA (km)]
  Ruta: Lisboa -> Faro -> Sevilla -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Vienna -> Warsaw -> Bialystok -> Vilnius -> Riga -> Tallinn -> Helsinki
  Distancia total: 4691 km
  Tiempo total:    63:50 h:mm
  Numero de tramos:15
  Contadores -> push: 81 pop: 78 pop descartados: 2 relajaciones: 80

[TREN - MAS RAPIDA (tiempo)]
  Ruta: Lisboa -> Faro -> Sevilla -> Madrid -> Barcelona -> Montpellier -> Marseille -> Lyon -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki
  Distancia total: 5642 km
  Tiempo total:    46:51 h:mm
  Numero de tramos:14
  Contadores -> push: 82 pop: 76 pop descartados: 6 relajaciones: 81

[CARRO - MAS CORTA (km)]
  Ruta: Lisboa -> Faro -> Sevilla -> Madrid -> Bordeaux -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki
  Distancia total: 5207 km
  Tiempo total:    55:57 h:mm
  Numero de tramos:11
  Contadores -> push: 83 pop: 80 pop descartados: 3 relajaciones: 82

[CARRO - MAS RAPIDA (tiempo)]
  Ruta: Lisboa -> Faro -> Sevilla -> Madrid -> Bordeaux -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki
  Distancia total: 5207 km
  Tiempo total:    55:57 h:mm
  Numero de tramos:11
  Contadores -> push: 82 pop: 80 pop descartados: 2 relajaciones: 81
```
**Comparacion:**
- **Tren mas corta vs. mas rapida:** La ruta mas corta en tren recorre 4691 km en 63:50 h:mm (15 tramos, pasando por Europa Central y del Este), mientras que la mas rapida recorre 5642 km (+951 km) pero tarda 46:51 h:mm (-16:59 h:mm, 14 tramos) aprovechando lineas de alta velocidad por Madrid, Paris y Escandinavia.
- **Carro mas corta vs. mas rapida:** En carro ambas metricas coinciden en la misma ruta de 11 tramos (5207 km en 55:57 h:mm).
- **Tren vs. carro:** El tren logra tanto la menor distancia absoluta (4691 km) como el menor tiempo absoluto (46:51 h:mm), superando al carro por 9:06 h:mm en tiempo minimo.

### Caso 2: Barcelona -> Sevilla y Sevilla -> Barcelona (Comparacion en ambos sentidos)
```text
OPCION 4: RUTAS ENTRE DOS CIUDADES
Ciudad de origen: Barcelona
Ciudad de destino: Sevilla
Prediccion: La ruta mas corta y la mas rapida seran la misma? Sera mas rapido el tren o el carro?
Tu prediccion: "En ambos sentidos deberia ser similar, aunque puede variar por conexiones o tiempos"

Calculando rutas de Barcelona a Sevilla...

[TREN - MAS CORTA (km)]
  Ruta: Barcelona -> Sevilla
  Distancia total: 550 km
  Tiempo total:    5:40 h:mm
  Numero de tramos:1
  Contadores -> push: 10 pop: 6 pop descartados: 0 relajaciones: 9

[TREN - MAS RAPIDA (tiempo)]
  Ruta: Barcelona -> Madrid -> Sevilla
  Distancia total: 1099 km
  Tiempo total:    5:20 h:mm
  Numero de tramos:2
  Contadores -> push: 17 pop: 7 pop descartados: 0 relajaciones: 16

[CARRO - MAS CORTA (km)]
  Ruta: Barcelona -> Sevilla
  Distancia total: 994 km
  Tiempo total:    9:49 h:mm
  Numero de tramos:1
  Contadores -> push: 22 pop: 11 pop descartados: 0 relajaciones: 21

[CARRO - MAS RAPIDA (tiempo)]
  Ruta: Barcelona -> Sevilla
  Distancia total: 994 km
  Tiempo total:    9:49 h:mm
  Numero de tramos:1
  Contadores -> push: 18 pop: 9 pop descartados: 1 relajaciones: 17
```

```text
OPCION 4: RUTAS ENTRE DOS CIUDADES
Ciudad de origen: Sevilla
Ciudad de destino: Barcelona
Prediccion: La ruta mas corta y la mas rapida seran la misma? Sera mas rapido el tren o el carro?
Tu prediccion: "Deberia ser igual o muy parecida a Barcelona -> Sevilla"

Calculando rutas de Sevilla a Barcelona...

[TREN - MAS CORTA (km)]
  Ruta: Sevilla -> Barcelona
  Distancia total: 550 km
  Tiempo total:    5:40 h:mm
  Numero de tramos:1
  Contadores -> push: 12 pop: 5 pop descartados: 0 relajaciones: 11

[TREN - MAS RAPIDA (tiempo)]
  Ruta: Sevilla -> Madrid -> Barcelona
  Distancia total: 1099 km
  Tiempo total:    5:05 h:mm
  Numero de tramos:2
  Contadores -> push: 11 pop: 3 pop descartados: 0 relajaciones: 10

[CARRO - MAS CORTA (km)]
  Ruta: Sevilla -> Barcelona
  Distancia total: 993 km
  Tiempo total:    10:16 h:mm
  Numero de tramos:1
  Contadores -> push: 12 pop: 11 pop descartados: 0 relajaciones: 11

[CARRO - MAS RAPIDA (tiempo)]
  Ruta: Sevilla -> Madrid -> Barcelona
  Distancia total: 1056 km
  Tiempo total:    9:20 h:mm
  Numero de tramos:2
  Contadores -> push: 13 pop: 11 pop descartados: 0 relajaciones: 12
```
**Comparacion en ambos sentidos:**
- El grafo es **dirigido y asimetrico** en tiempos y distancias:
  - **En tren:** La ruta mas corta es directa en ambos sentidos (550 km, 5:40 h:mm), mientras que la mas rapida hace escala en Madrid (1099 km), tardando 5:20 h:mm de Barcelona a Sevilla y 5:05 h:mm de Sevilla a Barcelona.
  - **En carro:** De Barcelona a Sevilla la ruta directa es tanto la mas corta como la mas rapida (994 km, 9:49 h:mm). De Sevilla a Barcelona, la ruta directa es 1 km mas corta (993 km) pero mas lenta (10:16 h:mm), por lo que la opcion mas rapida cambia a `Sevilla -> Madrid -> Barcelona` (1056 km, 9:20 h:mm).

### Caso 3: Madrid -> Dubrovnik (Comportamiento cuando un medio no conecta las ciudades)
```text
OPCION 4: RUTAS ENTRE DOS CIUDADES
Ciudad de origen: Madrid
Ciudad de destino: Dubrovnik
Prediccion: La ruta mas corta y la mas rapida seran la misma? Sera mas rapido el tren o el carro?
Tu prediccion: "Posiblemente no haya conexion en tren hacia Dubrovnik"

Calculando rutas de Madrid a Dubrovnik...

[TREN - MAS CORTA (km)]
  No existe ruta disponible por este medio.
  Contadores -> push: 83 pop: 83 pop descartados: 2 relajaciones: 82

[TREN - MAS RAPIDA (tiempo)]
  No existe ruta disponible por este medio.
  Contadores -> push: 87 pop: 87 pop descartados: 6 relajaciones: 86

[CARRO - MAS CORTA (km)]
  Ruta: Madrid -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Ljubljana -> Zagreb -> Split -> Dubrovnik
  Distancia total: 2719 km
  Tiempo total:    32:22 h:mm
  Numero de tramos:10
  Contadores -> push: 63 pop: 57 pop descartados: 2 relajaciones: 62

[CARRO - MAS RAPIDA (tiempo)]
  Ruta: Madrid -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Ljubljana -> Zagreb -> Split -> Dubrovnik
  Distancia total: 2719 km
  Tiempo total:    32:22 h:mm
  Numero de tramos:10
  Contadores -> push: 66 pop: 58 pop descartados: 1 relajaciones: 65
```

### Caso 4: Madrid -> Reykjavik (Comportamiento cuando no existe ninguna ruta)
```text
OPCION 4: RUTAS ENTRE DOS CIUDADES
Ciudad de origen: Madrid
Ciudad de destino: Reykjavik
Prediccion: La ruta mas corta y la mas rapida seran la misma? Sera mas rapido el tren o el carro?
Tu prediccion: "Reykjavik es una isla, asi que no deberia existir ruta ni en tren ni en carro"

Calculando rutas de Madrid a Reykjavik...

[TREN - MAS CORTA (km)]
  No existe ruta disponible por este medio.
  Contadores -> push: 83 pop: 83 pop descartados: 2 relajaciones: 82

[TREN - MAS RAPIDA (tiempo)]
  No existe ruta disponible por este medio.
  Contadores -> push: 87 pop: 87 pop descartados: 6 relajaciones: 86

[CARRO - MAS CORTA (km)]
  No existe ruta disponible por este medio.
  Contadores -> push: 85 pop: 85 pop descartados: 3 relajaciones: 84

[CARRO - MAS RAPIDA (tiempo)]
  No existe ruta disponible por este medio.
  Contadores -> push: 83 pop: 83 pop descartados: 1 relajaciones: 82
```

### Caso 5: Busqueda de ciudad que aparece solo en un renglon invalido
- Ciudad consultada del reporte de carga: `Graz` (aparece unicamente en la linea 68 de `EuropeCities2026.csv`, la cual fue descartada por no tener exactamente 6 campos: `Graz,Vienna,2:35,210`).
```text
OPCION 4: RUTAS ENTRE DOS CIUDADES
Ciudad de origen: Graz
La ciudad de origen 'Graz' no existe. Vuelve a pedirla.
Ciudad de origen:
```

### Caso 6: Madrid -> Barcelona (Pareja elegida donde la ruta mas corta y la mas rapida son diferentes)
```text
OPCION 4: RUTAS ENTRE DOS CIUDADES
Ciudad de origen: Madrid
Ciudad de destino: Barcelona
Prediccion: La ruta mas corta y la mas rapida seran la misma? Sera mas rapido el tren o el carro?
Tu prediccion: "La ruta mas corta y la mas rapida podrian ser la misma"

Calculando rutas de Madrid a Barcelona...

[TREN - MAS CORTA (km)]
  Ruta: Madrid -> Valencia -> Barcelona
  Distancia total: 619 km
  Tiempo total:    5:50 h:mm
  Numero de tramos:2
  Contadores -> push: 11 pop: 8 pop descartados: 0 relajaciones: 10

[TREN - MAS RAPIDA (tiempo)]
  Ruta: Madrid -> Barcelona
  Distancia total: 625 km
  Tiempo total:    2:30 h:mm
  Numero de tramos:1
  Contadores -> push: 9 pop: 2 pop descartados: 0 relajaciones: 8

[CARRO - MAS CORTA (km)]
  Ruta: Madrid -> Barcelona
  Distancia total: 626 km
  Tiempo total:    6:25 h:mm
  Numero de tramos:1
  Contadores -> push: 10 pop: 8 pop descartados: 0 relajaciones: 9

[CARRO - MAS RAPIDA (tiempo)]
  Ruta: Madrid -> Barcelona
  Distancia total: 626 km
  Tiempo total:    6:25 h:mm
  Numero de tramos:1
  Contadores -> push: 10 pop: 8 pop descartados: 0 relajaciones: 9
```
**Analisis:** En tren, la ruta mas corta pasa por Valencia (`Madrid -> Valencia -> Barcelona`, 619 km en 5:50 h:mm), mientras que la mas rapida es la linea directa de alta velocidad (`Madrid -> Barcelona`, 625 km en 2:30 h:mm).