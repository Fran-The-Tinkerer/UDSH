# UDSH — Milestone 02: Infraestructura

**Versión:** 0.2.0 — Infrastructure  
**Estado:** COMPLETADO  
**Fecha:** 27/11/2026

## 1. Objetivo del milestone

Construir una infraestructura sólida para distribuir y utilizar UDSH como biblioteca C++ independiente.

El objetivo fue permitir que otros desarrolladores puedan integrar UDSH en sus proyectos mediante CMake, sin necesidad de incorporar directamente el código fuente de la biblioteca.

## 2. Entorno de desarrollo

Se mantiene el entorno establecido durante el Milestone 1:

- Sistema operativo: CachyOS Linux.
- Lenguaje: C++23.
- Compilador: GCC 16.2.1.
- Build system: CMake 4.5.1.
- Generador: Ninja 1.13.2.
- Framework gráfico: Qt 6.12.1 Widgets.
- Editor: Visual Studio Code.

## 3. Compilación STATIC y SHARED

Se implementó soporte para generar UDSH como biblioteca estática o dinámica mediante la variable de CMake:

`BUILD_SHARED_LIBS`

Se utiliza `add_library()` sin especificar explícitamente el tipo de biblioteca, permitiendo que CMake determine el tipo según la configuración.

Configuraciones utilizadas:

- `BUILD_SHARED_LIBS=OFF`: biblioteca STATIC.
- `BUILD_SHARED_LIBS=ON`: biblioteca SHARED.

Se comprobaron ambas variantes mediante compilaciones independientes.

Archivos generados:

- STATIC: `libUDSH.a`
- SHARED: `libUDSH.so`

También se verificó la exportación de los símbolos públicos de la biblioteca dinámica mediante `nm -D -C`.

## 4. Instalación de la biblioteca

Se implementaron reglas de instalación mediante `install()`.

La instalación incluye:

- Encabezados públicos en `include/UDSH/`.
- Bibliotecas estáticas en `lib/`.
- Bibliotecas dinámicas en `lib/`.
- Archivos de exportación de CMake.

Se utilizaron directorios de instalación independientes:

- `install-static/`
- `install-shared/`

Esto permite mantener ambas variantes instaladas simultáneamente para realizar pruebas.

## 5. Exportación de targets CMake

Se implementó la exportación de targets mediante `install(EXPORT)`.

El target público de la biblioteca es:

`UDSH::UDSH`

Se configuró el namespace `UDSH::` para proporcionar una interfaz consistente a los proyectos externos.

Los archivos generados incluyen:

- `UDSHTargets.cmake`
- `UDSHTargets-noconfig.cmake`

La biblioteca puede utilizarse desde otros proyectos sin necesidad de conocer su estructura interna.

## 6. Integración con find_package()

Se implementó la configuración necesaria para permitir que proyectos externos encuentren UDSH mediante:

`find_package(UDSH REQUIRED)`

Se creó el archivo de plantilla:

`Library/cmake/UDSH/UDSHConfig.cmake.in`

Contenido:

```cmake
@PACKAGE_INIT@

include("${CMAKE_CURRENT_LIST_DIR}/UDSHTargets.cmake")

check_required_components(UDSH)
```

Se utilizó `CMakePackageConfigHelpers` y `configure_package_config_file()` para generar `UDSHConfig.cmake`.

También se configuró la generación de `UDSHConfigVersion.cmake` para proporcionar información de versión del paquete.

Los archivos de configuración se instalan en:

`lib/cmake/UDSH/`

## 7. Prueba de integración externa

Se creó un proyecto independiente en:

`Tests/ExternalProject/`

Su `CMakeLists.txt` utiliza:

```cmake
cmake_minimum_required(VERSION 3.20)

project(UDSHExternalTest LANGUAGES CXX)

find_package(UDSH REQUIRED)

add_executable(ExternalTest main.cpp)

target_link_libraries(ExternalTest
    PRIVATE
        UDSH::UDSH
)
```

El archivo `main.cpp` incluye el encabezado público y utiliza las funciones iniciales de UDSH:

```cpp
#include <UDSH/UDSH.hpp>

int main() {
    UDSH::Initialize();
    UDSH::Shutdown();

    return 0;
}
```

Se comprobó exitosamente:

- Configuración del proyecto externo con la instalación STATIC.
- Compilación y enlazado con STATIC.
- Ejecución del programa.
- Configuración del proyecto externo con la instalación SHARED.
- Compilación y enlazado con SHARED.
- Ejecución del programa.

Ambas variantes funcionaron correctamente.

## 8. Estado final

Se completaron los siguientes objetivos:

- [x] Soporte para bibliotecas STATIC.
- [x] Soporte para bibliotecas SHARED.
- [x] Selección mediante `BUILD_SHARED_LIBS`.
- [x] Instalación de bibliotecas.
- [x] Instalación de encabezados públicos.
- [x] Exportación de targets CMake.
- [x] Namespace `UDSH::`.
- [x] Generación de `UDSHConfig.cmake`.
- [x] Generación de `UDSHConfigVersion.cmake`.
- [x] Compatibilidad con `find_package()`.
- [x] Integración desde un proyecto externo.
- [x] Pruebas de STATIC y SHARED.

**Resultado:** UDSH ya puede distribuirse e integrarse como una biblioteca C++ independiente mediante CMake.

## 9. Decisiones técnicas

- Se mantiene una API pública independiente de la implementación interna.
- Los consumidores utilizan el target `UDSH::UDSH`.
- Se permite distribuir UDSH como biblioteca estática o dinámica.
- Las instalaciones STATIC y SHARED se mantienen separadas para facilitar las pruebas.
- Se pospone la integración de CTest para el siguiente milestone, sin bloquear el desarrollo del Core.

## 10. Próximo milestone

### Milestone 03 — Core

Objetivos:

1. Diseñar la arquitectura interna de controladores.
2. Implementar la detección de dispositivos.
3. Identificar los controladores conectados.
4. Detectar las capacidades reales de cada dispositivo.
5. Implementar la gestión del ciclo de vida de los controladores.
6. Incorporar pruebas automatizadas mediante CTest.

Se deberá mantener la separación entre la API pública y los backends internos específicos de cada plataforma y dispositivo.

---

**Fin del Milestone 02 — Infraestructura.**