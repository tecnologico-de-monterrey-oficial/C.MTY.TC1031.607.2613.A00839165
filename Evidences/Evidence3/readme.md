# Evidencia 3: Actividad Integral de Estructuras de Datos Jerárquicas

Proyecto desarrollado en C++ enfocado en la implementación desde cero (sin contenedores asociativos ni algoritmos de ordenamiento de la STL) de un **Heap Binario genérico** (`MaxHeap` / `MinHeap`), **Heap Sort** y un **Árbol Binario de Búsqueda (BST)** con conteo de frecuencias para el análisis, validación y consulta eficiente de registros de seguridad (`log607-3.json`).

---

Evidence3/
├── NodeT.h              # Plantilla de nodo para el BST con contador de apariciones
├── BST.h                # Implementación de Árbol Binario de Búsqueda (insert, search con comparaciones, size, height, inorden)
├── Heap.h               # Plantilla de Heap Binario genérico con comparador, contador de comparaciones y heapSort
├── Registro.h           # Estructura de registro con validación de fechas/horas, conversión IPv4 a uint32_t y ordenamiento global
├── tests.cpp            # Suite de pruebas unitarias y casos borde para Heap, BST, heapSort y Registro
├── main.cpp             # Aplicación principal con lectura/validación de JSON y menú interactivo (Opciones 1 a 5)
├── log607-3.json        # Archivo de entrada con los registros de bitácora en formato JSON
├── output607-1.out      # Salida generada por Opción 1 (registros ordenados de Mayor a Menor vía MaxHeap)
├── output607-2.out      # Salida generada por Opción 2 (registros ordenados de Menor a Mayor vía MinHeap)
├── ReflexEvidencia3.pdf # Documento de análisis de complejidad, capturas, comparativas y reflexión individual
└── README.md            # Documentación general del proyecto


---

## Requisitos, Compilación y Ejecución

### Requisitos
* Compilador de C++ compatible con el estándar **C++17** o superior (`g++`, `clang++` o MSVC).
* El archivo `log607-3.json` debe encontrarse en el mismo directorio desde donde se ejecute el binario principal.

1. Compilar y ejecutar las pruebas unitarias (tests.cpp)

g++ -std=c++17 -O2 -Wall -Wextra tests.cpp -o tests
./tests


2. Compilar y ejecutar la aplicación principal (main.cpp)

g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o app
./app


## Funcionalidades Principales

1. **Validación estricta de bitácora (`log607-3.json`):** Verifica existencia y tipo de campos, meses válidos (`Jan`–`Dec`), coherencia de días respecto al mes y años bisiestos, formato de hora (`HH:MM:SS`), direcciones IPv4 con exactamente 4 octetos en rango `[0, 255]` sin ceros a la izquierda inválidos y mensajes no vacíos.
2. **Ordenamiento con Heap Sort (`Opción 1` y `Opción 2`):** Evalúa la predicción del usuario sobre el crecimiento asintótico de comparaciones (On log n), ordena los registros válidos mediante `MaxHeap` o `MinHeap` según el criterio global (**IP -> Fecha -> Hora -> Mensaje**) y exporta los resultados a `output607-1.out` y `output607-2.out`.
3. **Top 10 IPs con más incidentes (`Opción 3`):** Recorre el BST en inorden, inserta los pares `(IP, frecuencia)` en un `MaxHeap` (desempatando por IP menor numéricamente) y reporta si existen empates fuera del puesto 10.
4. **Consulta eficiente por IP (`Opción 4`):** Busca una dirección IPv4 validada en el BST, reportando apariciones, comparaciones efectuadas y la altura actual del árbol frente a la cota teórica balanceada  log_2 n.

---

## Uso de Inteligencia Artificial (Prompts y Metodología)

Durante el desarrollo de la evidencia se utilizó **Gemini** como herramienta de apoyo:

* **Revisión de requisitos y arquitectura:** Se solicitó resumir las restricciones de la actividad (prohibición de estructuras asociativas/ordenamiento de la STL, comparación numérica de IPs como `uint32_t` y métricas requeridas) para diseñar los contratos de las clases antes de codificar.
* **Adaptación de estructuras base:** A partir de implementaciones previas de `NodeT`, `BST`, `Heap` y `MinHeap`, se pidió unificar el Heap en una sola plantilla genérica con comparador (`std::less` / `std::greater`), contador de comparaciones en `siftUp`/`siftDown` y cálculo de altura, así como extender el BST para almacenar frecuencias por nodo y contabilizar comparaciones en `search`.
* **Validación y parser autónomo:** Se solicitó apoyo para estructurar las reglas de validación de fechas bisiestas, rangos de hora, octetos IPv4 y un parser JSON línea por línea sin dependencias externas, verificando cada módulo mediante casos borde en `tests.cpp`.

---

## Video Explicativo
* **Enlace al video:** `[INSERTAR AQUÍ EL ENLACE A TU VIDEO (YouTube / Google Drive con permisos de lectura)]`
