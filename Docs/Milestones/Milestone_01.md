
# UDSH — Milestone 01: Fundación

**Versión:** 0.1.0 — Initial Prototype  
**Estado:** COMPLETADO  
**Fecha:** 27/11/2026

## 1. Objetivo del milestone

Establecer las bases del proyecto UDSH (Universal DualSense Haptics), creando su estructura inicial, configurando las herramientas de desarrollo e integrando por primera vez la biblioteca C++ con la aplicación gráfica.

El objetivo fue conseguir un prototipo funcional sobre el cual construir el resto del ecosistema.

## 2. Entorno de desarrollo

- Sistema operativo: CachyOS Linux.
- Lenguaje: C++23.
- Compilador: GCC 16.2.1.
- Build system: CMake 4.5.1.
- Generador: Ninja 1.13.2.
- Framework gráfico: Qt 6.12.1 Widgets.
- Editor: Visual Studio Code.

## 3. Estructura creada

Ubicación del repositorio:

`~/Nuclear Launch Codes/UDSH`

Estructura actual:

```text
UDSH/
├── Library/
│   ├── include/
│   │   └── UDSH/
│   │       └── UDSH.hpp
│   ├── src/
│   │   ├── Core/
│   │   │   └── UDSH.cpp
│   │   ├── Haptics/
│   │   └── Controllers/
│   └── CMakeLists.txt
├── App/
│   ├── src/
│   │   └── main.cpp
│   ├── resources/
│   └── CMakeLists.txt
├── Tests/
├── Examples/
├── CMakeLists.txt
└── build/
```

## 4. Biblioteca UDSH

Se creó la estructura inicial de una biblioteca C++ independiente.

### API pública

Archivo: `Library/include/UDSH/UDSH.hpp`

Se definieron las primeras funciones públicas:

- `UDSH::Initialize()`
- `UDSH::Shutdown()`

Estas funciones todavía no implementan operaciones internas. Constituyen el punto de partida del ciclo de vida de la biblioteca.

Se estableció la separación entre:

- `include/`: encabezados públicos.
- `src/`: implementación interna.

La inclusión pública prevista es:

`#include <UDSH/UDSH.hpp>`

### Implementación interna

Archivo: `Library/src/Core/UDSH.cpp`

Se implementaron las definiciones de `Initialize()` y `Shutdown()`, actualmente vacías.

## 5. Aplicación UDSH App

Se creó una aplicación gráfica utilizando Qt 6 Widgets.

Archivo principal: `App/src/main.cpp`.

Funcionalidades actuales:

- Inicialización de `QApplication`.
- Inicialización de UDSH.
- Creación de una ventana mediante `QLabel`.
- Configuración del título y dimensiones.
- Ejecución del ciclo de eventos de Qt.
- Cierre de UDSH al finalizar la aplicación.

La ventana muestra el texto:

`Universal DualSense Haptics`

Dimensiones iniciales: 500 × 300 píxeles.

## 6. Integración entre componentes

Se configuró CMake para compilar ambos componentes y vincular la aplicación con la biblioteca.

La aplicación utiliza el target:

`UDSH::UDSH`

Esto establece la base para que UDSH App utilice la misma biblioteca pública que posteriormente podrán integrar aplicaciones externas.

## 7. Problemas encontrados y soluciones

### Duplicación de targets en CMake

Se declaró dos veces `add_library(UDSH STATIC)`, provocando un conflicto de nombres.

Se solucionó eliminando la declaración duplicada.

### IntelliSense no encontraba encabezados

VS Code mostraba errores en los includes de Qt.

El problema era que se había abierto la carpeta padre del proyecto (`Nuclear Launch Codes`) en lugar de la carpeta específica `UDSH`.

Se corrigió abriendo el directorio correcto.

También se generó `compile_commands.json` para facilitar la integración entre CMake e IntelliSense.

### Conceptos de C++ aprendidos

Durante este milestone se trabajó sobre:

- Parámetros de funciones.
- Argumentos de línea de comandos.
- `argc` y `argv`.
- Función `main()`.
- Declaraciones y definiciones.
- Archivos `.hpp` y `.cpp`.
- Namespaces.
- Creación de objetos.
- Llamadas a funciones.
- Ciclo de eventos de Qt.

## 8. Estado final

Se consiguió:

- [x] Crear la estructura del repositorio.
- [x] Configurar CMake.
- [x] Configurar Ninja.
- [x] Integrar Qt 6.
- [x] Crear la API pública inicial.
- [x] Implementar las primeras funciones.
- [x] Crear UDSH App.
- [x] Integrar Library con App.
- [x] Configurar IntelliSense.
- [x] Compilar el proyecto.
- [x] Ejecutar correctamente la aplicación gráfica.

**Resultado:** primer prototipo funcional de UDSH.

## 9. Hardware de pruebas

Se utilizará temporalmente el mando DualSense Forgery.

Limitaciones conocidas:
- No tiene gatillos adaptativos.
- No tiene micrófono integrado.

El desarrollo inicial deberá limitarse a las capacidades que realmente soporte.

## 10. Próximo milestone

### Milestone 02 — Infraestructura

Objetivos:

1. Permitir compilar UDSH como biblioteca STATIC o SHARED.
2. Implementar reglas de instalación.
3. Exportar targets de CMake.
4. Permitir utilizar `find_package(UDSH REQUIRED)`.
5. Incorporar pruebas automatizadas.

La primera tarea pendiente es implementar y comprobar la selección STATIC/SHARED mediante `BUILD_SHARED_LIBS`.

---

**Fin del Milestone 01 — Fundación.**
