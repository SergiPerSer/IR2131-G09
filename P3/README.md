**Grupo:** G09\
**Identificador:** G09-2627

# Práctica 3 - Plataformas IoT: AWS IoT y Node-RED

## E01 - Conexión del Argon con AWS IoT Core

**Estado:** Pendiente

### Artefactos

-   [Proyecto de Particle Workbench](src/E01/)
-   [Política de AWS IoT Core](src/E01/policy.json)

### Evidencias

-   ![Mensajes de telemetría en AWS IoT Core](evidencias/E01-aws.png)

-   ![Respuesta PING en Particle Console](evidencias/E01-console.png)

### Validación

-   Cambiando `CLIENT_ID` por otro valor, ¿qué ocurre con
    `awsConnected`? ¿Qué parte de la política provoca ese
    comportamiento?
-   ¿Por qué el Argon necesita un certificado y una clave para
    conectarse a AWS IoT Core, mientras que no los necesitaba con
    Mosquitto en la Práctica 2?
-   Comprobar que llegan mensajes al tópico
    `IR2131/2627/G09/P3/aws/telemetry` y que `mqttReply` contiene el
    mensaje `PING` recibido por `IR2131/2627/G09/P3/aws/command`.

## E02 - Regulación del LED según la luz ambiental

**Estado:** Pendiente

### Artefactos

-   [Proyecto de Particle Workbench](src/E02/)

### Evidencias

-   [Vídeo de la prueba con el sensor, el LED y la identificación del
    grupo](ENLACE_AL_VIDEO)
-   [Capturas adicionales](evidencias/)

### Validación

Registrar en una tabla los valores de `light` y `brightness` con el
sensor cubierto y con el sensor iluminado.

  Condición del sensor     `light`    `brightness`
  ---------------------- ----------- --------------
  Cubierto                Pendiente    Pendiente
  Iluminado               Pendiente    Pendiente

¿Por qué `light` no llega siempre a la consigna? ¿Qué cambiaría si
`updateLight()` se ejecutase cada 2 segundos?

## E03 - Publicación del estado en la sombra

**Estado:** Pendiente

### Artefactos

-   [Proyecto de Particle Workbench](src/E03/)

### Evidencias

-   ![Actualizaciones aceptadas de la sombra](evidencias/E03-shadow1.png)
-   ![Actualizaciones aceptadas de la sombra](evidencias/E03-shadow2.png)

### Validación

Anotar los dos pares `light` y `brightness` observados en mensajes
`/update/accepted`.

  Mensaje                   `light`    `brightness`   `desiredLight`
  ----------------------- ----------- -------------- ----------------
  Primera actualización    Pendiente    Pendiente       Pendiente
  Segunda actualización    Pendiente    Pendiente       Pendiente

¿Qué información añade AWS en `/update/accepted` a la que publica el
Argon?

## E04 - Control del LED mediante el estado deseado

**Estado:** Pendiente

### Artefactos

-   [Proyecto de Particle Workbench](src/E04/)

### Evidencias

-   ![Mensaje delta y actualización aceptada](evidencias/E04-delta.png)

-   ![Consigna recibida en Particle Console](evidencias/E04-console.png)

### Validación

-   ¿Qué campos contiene el mensaje `delta` y por qué no aparecen
    `light` ni `brightness`?
-   ¿Cuánto tarda `reported.desiredLight` en coincidir con `desired` y
    de qué depende?
-   Si se cambia `desired` con el Argon desconectado, ¿recibirá el
    `delta` al reconectarse?
-   Consultar los tópicos `/shadow/get` en la documentación de AWS y
    explicar para qué sirven.

## E05 - Recepción de temperaturas en Node-RED

**Estado:** Pendiente

### Artefactos

-   [Programa del Argon](src/E05/)
-   [Flujo de Node-RED](src/E05/flows.json)

### Evidencias

-   ![Flujo y mensajes recibidos en el panel
    Debug](evidencias/E05-debug.png)

### Validación

-   ¿Qué recibiría el nodo `function` si se quitase el nodo `json` y qué
    haría con ese mensaje?
-   ¿Por qué se comprueba el campo `group` si el tópico MQTT ya incluye
    el identificador del grupo?
-   Comprobar que los mensajes válidos conservan `group`, `seq` y
    `source`, y que `msg.payload` contiene la temperatura como número.

## E06 - Filtrado de temperaturas

**Estado:** Pendiente

### Artefactos

-   [Flujo de Node-RED](src/E06/flows.json)

### Evidencias

-   ![Mensajes antes y después del filtro](evidencias/E06-filtro.png)

### Validación

La prueba indicada en el enunciado utiliza la secuencia `29,30,31,29`.
Completar la tabla según los mensajes observados en los Debug de E05 y
E06.

   Temperatura     `seq`     ¿Pasa el filtro?
  ------------- ----------- ------------------
      29 °C      Pendiente          No
      30 °C      Pendiente          No
      31 °C      Pendiente          Sí
      29 °C      Pendiente          No

El filtro debe dejar pasar únicamente temperaturas mayores que 30 °C.

## E07 - Promedios temporales

**Estado:** Pendiente

### Artefactos

-   [Flujo de Node-RED](src/E07/flows.json)

### Evidencias

-   ![Configuración del agregador y medias en
    Debug](evidencias/E07-promedios.png)

### Validación

Anotar al menos dos medias y la hora en que se han generado.

     Media    Hora
  ----------- -----------
   Pendiente  Pendiente
   Pendiente  Pendiente

Con una publicación cada 10 segundos, ¿cuántas lecturas entran en cada
media? ¿Por qué la media no se calcula utilizando la salida del filtro
de E06?

## E08 - Panel de visualización

**Estado:** Pendiente

### Artefactos

-   [Flujo de Node-RED](src/E08/flows.json)

### Evidencias

-   ![Panel con indicador, gráfica y último
    mensaje](evidencias/E08-panel.png)

### Validación

-   Anotar el último valor de temperatura y el `seq` que aparecen en el
    panel.
-   ¿Qué información aporta la gráfica de los últimos 10 minutos que no
    proporciona el indicador de la última temperatura?
-   Comprobar que el texto del panel muestra el origen del mensaje
    (`sensor` o `simulated`) y su secuencia.

## E09 - Alertas en el panel

**Estado:** Pendiente

### Artefactos

-   [Flujo de Node-RED](src/E09/flows.json)

### Evidencias

-   ![Panel con alerta activa para 36 °C](evidencias/E09-alerta.png)

-   ![Panel en estado normal tras recibir 34
    °C](evidencias/E09-normal.png)

### Validación

La prueba indicada utiliza la secuencia `34,35,36,34`.

-   ¿Qué muestra el panel cuando la temperatura es de 35 °C y por qué?
-   ¿Qué ocurriría si el flujo no tuviera la rama `otherwise`?
-   Comprobar que la alerta se activa para valores mayores que 35 °C y
    se retira para valores iguales o inferiores a 35 °C.

------------------------------------------------------------------------

## Contribución de los integrantes

  Integrante     Contribución principal
  -------------- ------------------------
  Integrante 1   Pendiente
  Integrante 2   Pendiente
  Integrante 3   Pendiente

## Uso de inteligencia artificial

El uso de herramientas de IA generativa se documenta en [IA.md](IA.md),
indicando la herramienta, el ejercicio, la finalidad y los prompts
utilizados. Si no se han utilizado estas herramientas, se indicará
expresamente en ese archivo.

## Declaración de autoría

Declaramos que hemos realizado, ejecutado y comprobado las tareas y las
evidencias de este cuaderno de campo. Hemos declarado en IA.md cualquier
uso de IA generativa. Todos los integrantes comprendemos el
funcionamiento de la solución que entregamos.
