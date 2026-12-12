**Grupo:** G09
**Identificador:** G09-2627

## E01 - Tópico y registros en Kafka

**Estado:** Completado

### Artefactos
- Sin código (comandos ejecutados en terminal SSH sobre el tópico `IR2131-G09-2627-temperature`)

### Evidencias
- ![Descripción del tópico y registros](evidencias/E01-topic.png)

### Validacion
- **Significado de `PartitionCount` y `ReplicationFactor`:** PartitionCount define en cuántas partes se divide un topic para escalar y paralelizar, mientras que ReplicationFactor define cuántas copias de cada partición existen entre los brokers para resistir fallos
- **Persistencia al reiniciar el consumidor vs. MQTT:** En este caso kafka almacena los registros de forma persistente en disco durante su tiempo de retención. Si se usa la flag --from-beginning se leerán los mensajes "retenidos" con el offset más antiguo disponible. En el caso de mqtt si no hay retención no se guardará ningún mensaje pero con la retención puesta solo se guardará el mensaje más reciente.

## E02 - Puente de MQTT a Kafka en Node-RED

**Estado:** Completado

### Artefactos
- [Proyecto Particle Workbench (Argon)](src/E02/)
- [Flujo Node-RED](src/E02/flows.json)

### Evidencias
- ![Montaje físico con identificador G09-2627](evidencias/E02-montaje.jpg)
- ![Flujo y panel Debug en Node-RED](evidencias/E02-debug.png)

### Validacion
- **Registro observado:** `seq = 680`, `offset = 218`
- **Asignación de `seq` y `offset`:** El broker de Kafka asigna el offset al escribir el registro en la partición y la secuencia es asignada por el propio argon particle dentro del codigo compilado. No coinciden porque son contadores de procesos totalmente independientes.
- **Efecto de configurar `acks = 0`:** En el caso de que acks sea 0 no se espera confirmación de la recepción del mensaje. Como consecuencia los mensajes enviados poseen menor fiabilidad ya que el sistema no avisaría de pérdidas de información por problemas de conexión o de disco.

## E03 - Lectura del tópico con Spark

**Estado:** Completado

### Artefactos
- [Notebook, sección E03](src/P4.ipynb)

### Evidencias
- ![Lectura en streaming de la tabla e03](evidencias/E03-lectura.png)

### Validacion
- **Observación seleccionada:** `seq = 104`, `offset = 519`, `event_time = 2026-12-08 19:17:35`, `kafka_time = 2026-12-08 19:17:36.672`
- **Diferencia entre `event_time` y `kafka_time`:** La diferencia entre event_time y kafka_time es que event_time muestra el tiempo en el que el mensaje se leyó desde el argon. Mientras que kafka_time es el tiempo en el que kafka recibió el mensaje. Podemos observar que hay un ligero retardo de la transmisión del mensaje del argon a kafka.
- **Ausencia de registros anteriores en `e03`:** Esto se debe a que en las definiciones iniciales read_topic() se inicializa con startingOffsets configurado a latest, por lo que la consulta solo muestra los ultimos mensajes de la consulta y no los anteriores a esta.

## E04 - Filtrado de temperaturas

**Estado:** Completado

### Artefactos
- [Notebook, sección E04](src/P4.ipynb)

### Evidencias
- ![Filtrado de temperaturas en e03 y e04](evidencias/E04-filtro.png)

### Validacion
#### Tabla de comprobación de valores de prueba (`test`)

| Temperatura ($^\circ\text{C}$) | `seq` | ¿Pasa el filtro (`> 30`)? |
| :--- | :--- | :--- |
| `29` | `652` | `NO` |
| `30` | `654` | `NO` |
| `31` | `657` | `SI` |
| `29` | `659` | `NO` |

- **Disponibilidad de datos descartados vs. nodo `gate` (P3):** Los valores descartados siguen estando disponibles ya que el filtrado se hace sobre el Data Frame creado en este ejercicio sin alterar ningun valor de kafka ni del Data Frame original. En la práctica anterior el nodo gate bloquea el mensaje filtrado en esa línea pero no en el origen. Esto significa que los datos pueden ser accedidos por otro suscriptor sin el nodo gate bloqueando el tráfico de los mensajes no deseados. En resumen, los dos métodos son parecidos pero mientras que gate filtra mientras se mandan los datos, en kafka-spark los datos se filtran una vez recibidos.

## E05 - Promedios en ventanas de 10 s

**Estado:** Completado

### Artefactos
- [Notebook, sección E05](src/P4.ipynb)

### Evidencias
- ![Ventanas fijas de 10 s y comprobación](evidencias/E05-ventanas.png)

### Validacion
- **Comprobación manual de una ventana terminada (`[inicio, fin)`):**
  - Lecturas incluidas en `e03` (`seq` y temperaturas): Como podemos observar en la imagen adjuntada podemos ver que los valores en la tabla de e03 nos dan una media de 22.0 grados
  - Media calculada manualmente vs. `avg_temperature` en `e05`: Cuando observamos la tabla superior, la de e05, observamos que ese intervalo tiene una media de 22.0 pero la ventana aun no se ha cerrado.
- **Número de lecturas por ventana:** Se esperaba que cada ventana de 10s tenga 5 lecturas (10/2 --> 5), sin embargo, podemos observar que en la imagen n (numero de lecturas) es 2. Esto se debe a que la ventana aun no ha cerrado, por lo tanto, aún falta para que lleguen el resto de lecturas
- **Actualización de la última fila:** La última fila cambia porque el outputMode utiliza el modo "complete", lo que significa que los valores se actualizan cuando llegan los mensajes de la ventana. Esto quiere decir que en una consulta n puede valer 2, sin embargo, en la siguiente valdrá 5 (el valor esperado) al haber recibido las nuevas lecturas y actualizado la variable.

## E06 - Promedios en ventanas deslizantes

**Estado:** Completado

### Artefactos
- [Notebook, sección E06](src/P4.ipynb)

### Evidencias
- ![Promedios en ventanas deslizantes](evidencias/E06-deslizantes.png)

### Validacion
- **Pertenencia de una lectura a múltiples ventanas:**
  - Lectura seleccionada de `e03`: `seq = 1428`, `event_time = 2026-12-08 20:01:17`
  - Ventana 1 en `e06`: `[ 2026-12-08 20:01:15, 2026-12-08 20:01:25]`
  - Ventana 2 en `e06`: `[ 2026-12-08 20:01:10, 2026-12-08 20:01:20]`
- **Frecuencia de ventanas por minuto:** E06 produce 12 ventanas por minuto mientras que E05 produce 6 ventanas por minuto (la mitad). Esto se debe a que e05 produce ventanas fijas cada 10segundos mientras que e06 produce ventanas de 10segundos cada 5 segundos.

## E07 - Detección de anomalías

**Estado:** Completado

### Artefactos
- [Notebook, sección E07](src/P4.ipynb)

### Evidencias
- ![Clasificación de anomalías en e07](evidencias/E07-anomalias.png)

### Validacion
#### Tabla de clasificación de valores de prueba (`test`)

| Temperatura ($^\circ\text{C}$) | `seq` | `status` |
| :--- | :--- | :--- |
| `-5` | `2206` | `ANOMALY` |
| `0` | `2208` | `NORMAL` |
| `25` | `2209` | `NORMAL` |
| `50` | `2211` | `NORMAL` |
| `55` | `2213` | `ANOMALY` |

- **Comportamiento en los extremos (`0` y `50`):** En los extremos tenemos una lectura NORMAL ya que en la lógica hemos incluido estos valores en el intervalo del F.when() antes del otherwise("ANOMALY"). 
- **Descarte de lecturas no válidas del sensor físico:** En el Argon Particle, no se publica hasta que la condición sensorok sea verdadera. En el caso de que llegara un JASON mal formado a Node-RED se descartaría en el bloque "Preparar registro", enviando null si hubiera algún problema

---

### Contribuciones del grupo

| Integrante | Contribución principal |
| :--- | :--- |
| *Sergi Pérez Serra* | *Programación y redacción del README.md* |
| *Luis Cobos Pérez* | *Programación y redacción del README.md* |

Declaramos que hemos realizado, ejecutado y comprobado las tareas y las evidencias de este cuaderno de campo. Hemos declarado en IA.md cualquier uso de IA generativa. Todos los integrantes comprendemos el funcionamiento de la solución que entregamos.
