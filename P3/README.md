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

**1. Cambio de `CLIENT_ID`.**

Al cambiar `CLIENT_ID` por un valor distinto del autorizado, AWS IoT Core rechaza la conexión y `awsConnected` permanece en `0`. La causa está en el recurso de la acción `iot:Connect` de la política, que restringe los identificadores de cliente permitidos. El identificador utilizado por el programa debe coincidir con el autorizado en el ARN del recurso `client/...`.

**2. Certificado y clave frente a Mosquitto.**

AWS IoT Core utiliza MQTT sobre TLS con autenticación mutua. El Argon necesita un certificado de dispositivo y su clave privada para demostrar su identidad, además del certificado CA raíz para verificar el servidor. La política asociada al certificado determina qué acciones puede realizar el dispositivo, por ejemplo conectarse, publicar o suscribirse.

En la configuración de Mosquitto utilizada en la Práctica 2 no se exigía esa autenticación mediante certificados; bastaba con conectarse a la dirección y al puerto del bróker.

**3. Comprobación práctica.**

Verificar en AWS IoT Core que llegan mensajes al tópico `IR2131/2627/G09/P3/aws/telemetry` y que `mqttReply` contiene `PING` después de recibirlo por `IR2131/2627/G09/P3/aws/command`. Esta comprobación debe documentarse con las evidencias reales del montaje.

## E02 - Regulación del LED según la luz ambiental

**Estado:** Pendiente

### Artefactos

-   [Proyecto de Particle Workbench](src/E02/)

### Evidencias

-   [Vídeo de la prueba con el sensor, el LED y la identificación del
    grupo](ENLACE_AL_VIDEO)
-   [Capturas adicionales](evidencias/)

### Validación

Registrar en la tabla los valores observados en Particle Console. Los valores numéricos dependen del sensor, de la iluminación y de la posición del montaje, por lo que deben obtenerse experimentalmente.

  Condición del sensor     `light`    `brightness`
  ---------------------- ----------- --------------
  Cubierto                Pendiente    Pendiente
  Iluminado               Pendiente    Pendiente

**¿Por qué `light` no llega siempre a la consigna?**

El valor medido depende de la luz ambiental y de la iluminación aportada por el propio LED. También influyen la resolución y el ruido del sensor, la conversión de la lectura analógica, los incrementos discretos del brillo y los límites del actuador (`brightness` entre 0 y 255). Por ello, el sistema puede estabilizarse cerca de la consigna sin alcanzar exactamente el valor solicitado.

**¿Qué cambiaría si `updateLight()` se ejecutase cada 2 segundos?**

La respuesta sería más lenta. Con un periodo de 200 ms se realizan cinco actualizaciones por segundo; con un periodo de 2 s solo se realizaría una cada dos segundos. El sistema tardaría más en compensar cambios de iluminación y en aproximarse al equilibrio, aunque la consigna no cambiaría.

## E03 - Publicación del estado en la sombra

**Estado:** Pendiente

### Artefactos

-   [Proyecto de Particle Workbench](src/E03/)

### Evidencias

-   ![Actualizaciones aceptadas de la sombra](evidencias/E03-shadow.png)

### Validación

Anotar los dos pares `light` y `brightness` observados en mensajes `/update/accepted`. Los valores deben copiarse de las capturas o de los mensajes reales de AWS; no pueden deducirse únicamente del enunciado.

  Mensaje                   `light`    `brightness`   `desiredLight`
  ----------------------- ----------- -------------- ----------------
  Primera actualización    Pendiente    Pendiente       50
  Segunda actualización    Pendiente    Pendiente       50

**¿Qué información añade AWS en `/update/accepted` a la que publica el Argon?**

AWS devuelve una confirmación de que la actualización se ha aceptado y añade metadatos de la sombra. Entre ellos se encuentran `metadata`, con marcas temporales asociadas a los campos, `version`, que identifica la versión del documento y aumenta con las actualizaciones aceptadas, y `timestamp`, que indica el instante de la actualización. El estado comunicado por el dispositivo queda reflejado en `state.reported`.

## E04 - Control del LED mediante el estado deseado

**Estado:** Pendiente

### Artefactos

-   [Proyecto de Particle Workbench](src/E04/)

### Evidencias

-   ![Mensaje delta y actualización aceptada](evidencias/E04-delta.png)

-   ![Consigna recibida en Particle Console](evidencias/E04-console.png)

### Validación

**1. ¿Qué campos contiene `delta` y por qué no aparecen `light` ni `brightness`?**

El mensaje `delta` contiene los campos del estado `desired` que todavía no coinciden con los del estado `reported`. Por ejemplo, si se cambia la consigna a 80 y el dispositivo aún informa de otro valor, el delta incluye `desiredLight: 80`. No incluye `light` ni `brightness` porque representan la lectura del sensor y el brillo actual del LED, no diferencias del estado deseado que se deban aplicar.

**2. ¿Cuánto tarda `reported.desiredLight` en coincidir con `desired` y de qué depende?**

El Argon recibe la nueva consigna mediante `delta` y actualiza su variable `desiredLight`. Después debe publicar el estado `reported`. Como el programa publica periódicamente cada 10 segundos, el tiempo depende del momento en que llega el delta dentro de ese ciclo: en condiciones normales, puede tardar hasta aproximadamente 10 segundos desde su recepción, más el tiempo de procesamiento y comunicación.

**3. Si se cambia `desired` con el Argon desconectado, ¿recibirá el `delta` al reconectarse?**

La sombra conserva el estado deseado mientras el dispositivo está desconectado, pero no se debe asumir que el mensaje MQTT `delta` se almacena como un mensaje pendiente para entregarlo posteriormente. Al reconectarse, el dispositivo debe recuperar el estado actual de la sombra, por ejemplo solicitándolo con `/shadow/get`, y aplicar el valor de `desired` que encuentre.

**4. ¿Para qué sirven los tópicos `/shadow/get`?**

Permiten solicitar a AWS IoT Core el documento actual de la sombra del dispositivo. Los tópicos asociados son:

| Tópico | Función |
|---|---|
| `/shadow/get` | Solicita el estado actual de la sombra. |
| `/shadow/get/accepted` | Devuelve el documento de la sombra cuando la solicitud se acepta. |
| `/shadow/get/rejected` | Informa de que la solicitud ha sido rechazada. |

Esta operación permite recuperar los estados `desired` y `reported`, por ejemplo después de un reinicio o de una desconexión.

## E05 - Recepción de temperaturas en Node-RED

**Estado:** Pendiente

### Artefactos

-   [Programa del Argon](src/E05/)
-   [Flujo de Node-RED](src/E05/flows.json)

### Evidencias

-   ![Flujo y mensajes recibidos en el panel
    Debug](evidencias/E05-debug.png)

### Validación

**1. ¿Qué recibiría el nodo `function` si se quitase el nodo `json` y qué haría con ese mensaje?**

El nodo `mqtt in` entrega el contenido recibido como texto JSON. Sin el nodo `json`, `msg.payload` seguiría siendo una cadena (`string`) y no un objeto JavaScript. Por ello, la comprobación inicial del código del nodo `function` detectaría que `data` no es un objeto:

```javascript
if (typeof data !== "object" || data === null) {
    error = "payload no es un objeto: falta el nodo json";
}
```

A continuación, el código ejecutaría `node.warn(error)` y devolvería `null`. Node-RED mostraría la advertencia en Debug y descartaría el mensaje, por lo que no llegaría a los nodos siguientes.

**2. ¿Por qué se comprueba el campo `group` si el tópico MQTT ya incluye el identificador del grupo?**

El tópico identifica el canal por el que llega el mensaje, mientras que `group` identifica al grupo declarado dentro de los propios datos. Comprobar ambos permite detectar errores de configuración o mensajes cuyo contenido no corresponde con el tópico. Por ejemplo, un mensaje recibido en el tópico de `G09-2627` pero cuyo JSON contiene `group: "G08-2627"` se rechaza porque el identificador no coincide con `GROUP_ID`.

**3. Comprobación de los mensajes válidos.**

Después de validar el mensaje, el nodo `function` conserva `group`, `seq` y `source` como propiedades de `msg` y asigna la temperatura numérica a `msg.payload`. La estructura resultante es equivalente a:

```json
{
  "group": "G09-2627",
  "seq": 12,
  "source": "sensor",
  "payload": 24.6
}
```

La captura de Debug debe mostrar al menos tres mensajes reales y permitir comprobar esos campos. Los valores de temperatura y `seq` deben corresponder a las lecturas obtenidas durante la ejecución.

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
