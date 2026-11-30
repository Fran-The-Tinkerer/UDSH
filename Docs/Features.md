# UDSH — Universal DualSense Haptics

**Documento de visión y especificaciones funcionales**

Versión: 0.1  
Estado: En desarrollo conceptual

---

## 1. Introducción

UDSH (Universal DualSense Haptics) es un proyecto de software cuyo objetivo es proporcionar una solución universal, extensible y multiplataforma para aprovechar las capacidades hápticas del controlador Sony DualSense.

El proyecto estará compuesto por dos elementos principales:

- **UDSH Library:** biblioteca de desarrollo encargada de la comunicación con el DualSense, el procesamiento de eventos y la generación de efectos hápticos.
- **UDSH App:** aplicación gráfica que permitirá configurar el controlador, administrar integraciones con videojuegos, descubrir eventos y personalizar las respuestas hápticas.

La característica diferencial de UDSH será su capacidad de interpretar información interna de determinados videojuegos para generar respuestas hápticas basadas directamente en acontecimientos del juego.

En lugar de limitarse a reproducir las vibraciones convencionales que envía un videojuego, UDSH buscará comprender qué está sucediendo y permitir que el usuario decida cómo quiere experimentarlo mediante el DualSense.

## 2. Objetivos principales

1. Proporcionar una interfaz unificada para acceder a las capacidades del DualSense.
2. Ofrecer compatibilidad multiplataforma, priorizando Linux, Windows y macOS.
3. Permitir generar y personalizar efectos hápticos.
4. Transformar vibraciones convencionales en respuestas hápticas más elaboradas.
5. Obtener información del estado de videojuegos compatibles.
6. Detectar, interpretar y organizar acontecimientos del juego.
7. Permitir que los usuarios personalicen la respuesta háptica asociada a cada acontecimiento.
8. Facilitar la creación y distribución de integraciones y perfiles comunitarios.

## 3. Arquitectura general

UDSH estará organizado en distintos componentes independientes.

### 3.1. UDSH Library

Será el núcleo del proyecto y proporcionará las funcionalidades necesarias para que otras aplicaciones puedan utilizar UDSH sin depender de la interfaz gráfica.

Sus responsabilidades incluirán:

- Comunicación con el DualSense mediante USB y Bluetooth.
- Gestión de dispositivos conectados.
- Control de vibración convencional y háptica.
- Gestión de Adaptive Triggers.
- Generación y procesamiento de efectos.
- Administración de eventos.
- Interpretación de perfiles.
- Gestión de integraciones con videojuegos.
- Exposición de una API pública para desarrolladores.

### 3.2. UDSH App

Será la interfaz gráfica del proyecto.

Permitirá:

- Administrar controladores conectados.
- Configurar parámetros del DualSense.
- Instalar y administrar integraciones.
- Explorar eventos detectados.
- Crear asociaciones entre eventos y efectos.
- Diseñar perfiles hápticos.
- Previsualizar efectos.
- Importar y exportar configuraciones.

La aplicación no deberá contener directamente toda la lógica del motor. Su función será interactuar con la biblioteca mediante una interfaz bien definida.

---

# 4. Game Integration System

Uno de los componentes más importantes de UDSH será el sistema de integración con videojuegos.

Su propósito será obtener información sobre el estado interno de un videojuego para identificar acontecimientos relevantes y transformarlos en eventos utilizables por el motor háptico.

### 4.1. Game State Observer

Será responsable de observar el estado del videojuego.

Dependiendo de las posibilidades de cada título, podrá utilizar diferentes fuentes:

- Lectura de memoria del proceso del videojuego.
- APIs de telemetría.
- Interfaces de modding.
- Plugins o interfaces oficiales.
- Otros mecanismos de observación compatibles.

La lectura de memoria tendrá prioridad cuando sea viable, siempre que pueda realizarse de forma controlada y sin modificar el estado del juego.

El sistema deberá ser adaptable a las particularidades de cada videojuego.

### 4.2. Game Adapters

Cada videojuego podrá contar con una integración específica denominada Game Adapter.

Su responsabilidad será conocer cómo obtener e interpretar la información relevante de ese título.

Por ejemplo, una integración de Sonic Frontiers podría identificar:

- Velocidad del personaje.
- Estado de aceleración.
- Estado de salto.
- Contacto con el suelo.
- Recepción de daño.
- Estado de combate.

Los nombres anteriores son ejemplos conceptuales y no presuponen que esas variables estén disponibles directamente en la memoria del juego.

Cada integración deberá traducir los datos específicos del videojuego a una representación común que UDSH pueda procesar.

### 4.3. Compatibilidad extensible

El sistema deberá permitir incorporar nuevos videojuegos sin modificar el funcionamiento interno del motor háptico.

La integración de cada título deberá mantenerse lo más independiente posible del resto del proyecto.

---

# 5. Event System

El Event System será responsable de transformar los datos obtenidos del videojuego en acontecimientos comprensibles para UDSH.

### 5.1. Event Detection

Detectará cambios relevantes en el estado del videojuego.

Por ejemplo:

- Inicio de una aceleración.
- Finalización de un salto.
- Recepción de un impacto.
- Inicio de un combate.
- Cambio de estado del personaje.

El sistema deberá distinguir entre estados continuos y acontecimientos puntuales.

Por ejemplo:

- `Boosting`: el personaje está acelerando.
- `BoostStarted`: acaba de comenzar la aceleración.
- `BoostEnded`: terminó la aceleración.

Esta distinción permitirá diseñar respuestas hápticas más precisas.

### 5.2. Event Registry

Los eventos identificados deberán almacenarse en un registro estructurado.

Cada evento podrá contener:

- Identificador único.
- Nombre.
- Categoría.
- Descripción.
- Condiciones de activación.
- Parámetros asociados.
- Frecuencia de actualización.
- Prioridad.
- Estado actual.

### 5.3. Event Mapping

El sistema deberá permitir asociar los datos específicos de cada videojuego con eventos universales de UDSH.

Por ejemplo:

| Evento interno | Evento UDSH |
|---|---|
| Inicio del boost | BoostStarted |
| Personaje en movimiento | Movement |
| Contacto con el suelo | GroundContact |
| Recepción de daño | DamageReceived |

Los eventos universales permitirán que el motor no dependa de las particularidades internas de cada videojuego.

### 5.4. Event Discovery

UDSH App deberá incluir una herramienta que permita explorar los eventos identificados por una integración.

El usuario podrá consultar:

- Eventos disponibles.
- Variables asociadas.
- Valores actuales.
- Cambios de estado.
- Parámetros detectados.
- Condiciones de activación.

Cuando sea técnicamente posible, la aplicación podrá ofrecer herramientas de diagnóstico para ayudar a los desarrolladores a identificar nuevos eventos.

La detección automática no deberá confundirse con la interpretación semántica: identificar una variable no significa conocer automáticamente su significado.

---

# 6. Haptics Engine

El Haptics Engine será responsable de transformar los eventos recibidos en respuestas físicas del DualSense.

Deberá funcionar independientemente de los videojuegos y de sus integraciones.

### 6.1. Effect Generator

Permitirá generar diferentes tipos de respuestas hápticas mediante las capacidades disponibles del controlador.

Entre ellas:

- Vibración de las empuñaduras.
- Patrones de vibración.
- Efectos hápticos avanzados.
- Adaptive Triggers.
- Combinaciones de diferentes respuestas.

### 6.2. Parameter Mapping

Permitirá asociar parámetros del videojuego con parámetros de los efectos hápticos.

Por ejemplo, la velocidad de un personaje podría controlar la intensidad de vibración.

Una función conceptual sería:

I(v) = Imax × clamp(v / vmax, 0, 1)

Donde:

- I representa la intensidad.
- v representa la velocidad actual.
- vmax representa la velocidad máxima de referencia.

Esto permitirá generar efectos dinámicos que respondan continuamente al estado del videojuego.

### 6.3. Effect Scheduler

Administrará la ejecución de los efectos.

Deberá contemplar:

- Prioridad entre efectos.
- Superposición de respuestas.
- Interrupción de efectos.
- Duración.
- Transiciones.
- Sincronización con los eventos.

El objetivo será evitar conflictos entre diferentes respuestas hápticas.

---

# 7. Haptic Mapping Editor

UDSH App incluirá un editor visual que permitirá personalizar cómo responde el DualSense ante cada acontecimiento del videojuego.

Será una de las características principales del proyecto.

### 7.1. Selección de eventos

El usuario podrá seleccionar un videojuego y explorar los eventos disponibles.

Después podrá elegir uno para configurar su respuesta háptica.

### 7.2. Personalización de efectos

Para cada evento se podrán configurar diferentes características:

- Intensidad.
- Duración.
- Frecuencia.
- Patrón.
- Empuñada izquierda.
- Empuñada derecha.
- Adaptive Triggers.
- Parámetros dinámicos.

Las opciones disponibles dependerán de las capacidades reales del DualSense y de las posibilidades de la API.

### 7.3. Dynamic Parameters

El usuario podrá asociar variables del videojuego con propiedades de los efectos.

Ejemplos:

| Parámetro del juego | Propiedad háptica |
|---|---|
| Velocidad | Intensidad |
| Aceleración | Frecuencia |
| Fuerza del impacto | Intensidad del impacto |
| Tiempo transcurrido | Duración |
| Estado del personaje | Tipo de efecto |

### 7.4. Effect Preview

El editor permitirá previsualizar los efectos configurados directamente en el DualSense.

Esto facilitará experimentar con diferentes configuraciones sin necesidad de modificar los archivos del perfil manualmente.

### 7.5. Independencia entre eventos y efectos

Los eventos deberán ser independientes de sus respuestas hápticas.

Por ejemplo, `BoostStarted` deberá conservar el mismo significado independientemente de que el usuario elija:

- Vibración alternada.
- Pulsaciones.
- Intensidad progresiva.
- Una combinación de efectos.

Esta separación permitirá personalizar las respuestas sin modificar la integración del videojuego.

---

# 8. Game Event Profiles y Haptic Profiles

UDSH deberá utilizar dos tipos de perfiles independientes.

### 8.1. Game Event Profile

Contendrá la información necesaria para detectar e interpretar los eventos de un videojuego.

Podrá incluir:

- Identificación del videojuego.
- Método de observación.
- Variables relevantes.
- Condiciones de detección.
- Definiciones de eventos.
- Parámetros disponibles.
- Información de compatibilidad.

### 8.2. Haptic Profile

Contendrá las configuraciones hápticas asociadas a los eventos.

Podrá incluir:

- Eventos asociados.
- Efectos configurados.
- Intensidades.
- Patrones.
- Duraciones.
- Parámetros dinámicos.
- Prioridades.

### 8.3. Distribución comunitaria

Los usuarios podrán compartir ambos tipos de perfiles.

Esto permitirá que una persona desarrolle una integración para detectar los eventos de un videojuego y que otras personas creen sus propias configuraciones hápticas sin tener que desarrollar nuevamente la integración.

También permitirá compartir diferentes interpretaciones hápticas para un mismo videojuego.

---

# 9. Transformación de vibraciones convencionales

UDSH también buscará ofrecer una alternativa para videojuegos que no dispongan de integraciones específicas.

En estos casos, el motor podrá recibir las señales de vibración convencionales del videojuego y transformarlas en respuestas hápticas más elaboradas.

Esto permitirá aprovechar las capacidades del DualSense incluso cuando no sea posible obtener información interna del videojuego.

La transformación podrá utilizar:

- Intensidad de vibración.
- Duración.
- Variaciones temporales.
- Patrones.
- Distribución entre empuñaduras.

Este sistema será independiente de las integraciones específicas.

---

# 10. Ejemplos de funcionamiento

### 10.1. Sonic Frontiers

Evento: `Boosting`

Información obtenida:

- Estado de aceleración.
- Velocidad del personaje.

Posible respuesta:

- Vibración alternada entre ambas empuñaduras.
- Intensidad dinámica según la velocidad.
- Variación del patrón según la aceleración.

Evento: `GroundContact`

Posible respuesta:

- Impacto háptico breve.
- Intensidad proporcional a la fuerza del aterrizaje, si puede obtenerse ese dato.

### 10.2. Shadow Generations

Evento: `AbilityActivated`

Posible respuesta:

- Efecto háptico específico.
- Respuesta diferenciada según la habilidad utilizada.

### 10.3. No Man's Sky

Evento: `ShipTakeoff`

Posible respuesta:

- Intensidad progresiva durante el despegue.
- Variación según el estado de la nave.

Evento: `Landing`

Posible respuesta:

- Respuesta háptica de impacto.
- Intensidad variable según las condiciones del aterrizaje.

Estos ejemplos representan comportamientos deseados, no funcionalidades ya implementadas.

---

# 11. Principios de diseño

UDSH deberá seguir algunos principios fundamentales:

**Modularidad:** cada componente deberá tener responsabilidades independientes.

**Multiplataforma:** el proyecto deberá evitar depender innecesariamente de tecnologías exclusivas de un sistema operativo.

**Extensibilidad:** incorporar videojuegos y nuevos efectos no deberá requerir modificar todo el proyecto.

**Independencia:** la biblioteca deberá poder utilizarse sin la aplicación gráfica.

**Personalización:** los usuarios deberán poder definir cómo quieren experimentar cada acontecimiento.

**Separación de responsabilidades:** detectar eventos, interpretarlos y generar efectos deberán ser procesos independientes.

**Rendimiento:** el sistema deberá minimizar la latencia entre la detección de un evento y su respuesta háptica.

**Seguridad:** las integraciones deberán priorizar la observación de solo lectura y evitar modificar procesos o memoria del videojuego.

---

# 12. Visión a largo plazo

El objetivo final de UDSH es construir un ecosistema en el que los desarrolladores puedan integrar fácilmente las capacidades del DualSense y los usuarios puedan personalizar completamente su experiencia háptica.

La combinación de una biblioteca independiente, un motor háptico extensible, integraciones específicas para videojuegos y un editor visual permitirá que UDSH vaya mucho más allá de una herramienta convencional de configuración de mandos.

**La meta no es simplemente hacer que el DualSense vibre. Es permitir que el DualSense responda a lo que realmente está sucediendo dentro del videojuego.**
