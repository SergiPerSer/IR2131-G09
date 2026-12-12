**Grupo:** G09
**Identificador:** G09-2627

## E01 - Tópico y registros en Kafka

**Estado:** Pendiente

### Artefactos
- Sin código (comandos ejecutados en terminal SSH sobre el tópico `IR2131-G09-2627-temperature`)

### Evidencias
- ![Descripción del tópico y registros](evidencias/E01-topic.png)

### Validacion
- **Significado de `PartitionCount` y `ReplicationFactor`:** PartitionCount define en cuántas partes se divide un topic para escalar y paralelizar, mientras que ReplicationFactor define cuántas copias de cada partición existen entre los brokers para resistir fallos
- **Persistencia al reiniciar el consumidor vs. MQTT:** En este caso kafka almacena los registros de forma persistente en disco durante su tiempo de retención. Si se usa la flag --from-beginning se leerán los mensajes "retenidos" con el offset más antiguo disponible. En el caso de mqtt si no hay retención no se guardará ningún mensaje pero con la retención puesta solo se guardará el mensaje más reciente.

## E02 - Puente de MQTT a Kafka en Node-RED

**Estado:** Pendiente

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

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E03](src/P4.ipynb)

### Evidencias
- ![Lectura en streaming de la tabla e03](evidencias/E03-lectura.png)

### Validacion
- **Observación seleccionada:** `seq = 104`, `offset = 519`, `event_time = 2026-12-08 19:17:35`, `kafka_time = 2026-12-08 19:17:36.672`
- **Diferencia entre `event_time` y `kafka_time`:** La diferencia entre event_time y kafka_time es que event_time muestra el tiempo en el que el mensaje se leyó desde el argon. Mientras que kafka_time es el tiempo en el que kafka recibió el mensaje. Podemos observar que hay un ligero retardo de la transmisión del mensaje del argon a kafka.
- **Ausencia de registros anteriores en `e03`:** Esto se debe a que en las definiciones iniciales read_topic() se inicializa con startingOffsets configurado a latest, por lo que la consulta solo muestra los ultimos mensajes de la consulta y no los anteriores a esta.

## E04 - Filtrado de temperaturas

**Estado:** Pendiente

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

- **Disponibilidad de datos descartados vs. nodo `gate` (P3):** *[Responder si las temperaturas filtradas siguen disponibles para otras consultas en Spark y compararlo con el comportamiento del nodo `gate` en Node-RED]*

## E05 - Promedios en ventanas de 10 s

**Estado:** Pendiente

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

**Estado:** Pendiente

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

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E07](src/P4.ipynb)

### Evidencias
- ![Clasificación de anomalías en e07](evidencias/E07-anomalias.png)

### Validacion
#### Tabla de clasificación de valores de prueba (`test`)

| Temperatura ($^\circ\text{C}$) | `seq` | `status` |
| :--- | :--- | :--- |
| `-5` | `2206` | *...* |
| `0` | `2208` | *...* |
| `25` | `2209` | *...* |
| `50` | *...* | *...* |
| `55` | *...* | *...* |

- **Comportamiento en los extremos (`0` y `50`):** *[Indicar qué estado reciben y qué parte exacta de la condición lo determina]*
- **Descarte de lecturas no válidas del sensor físico:** *[Explicar en qué punto exacto del recorrido (Argon, MQTT, Node-RED o Kafka) se descartan los fallos de lectura del DHT11]*

---

### Contribuciones del grupo

| Integrante | Contribución principal |
| :--- | :--- |
| *Integrante 1* | *Completar* |
| *Integrante 2* | *Completar* |
| *Integrante 3* | *Completar* |

Declaramos que hemos realizado, ejecutado y comprobado las tareas y las evidencias de este cuaderno de campo. Hemos declarado en IA.md cualquier uso de IA generativa. Todos los integrantes comprendemos el funcionamiento de la solución que entregamos.
