**Grupo:** G09
**Identificador:** G09-2627

## E01 - Tópico y registros en Kafka

**Estado:** Pendiente

### Artefactos
- Sin código (comandos ejecutados en terminal SSH sobre el tópico `IR2131-G09-2627-temperature`)

### Evidencias
- ![Descripción del tópico y registros](evidencias/E01-topic.png)

### Validacion
- **Significado de `PartitionCount` y `ReplicationFactor`:** *[Completar a partir de `--describe`]*
- **Persistencia al reiniciar el consumidor vs. MQTT:** *[Explicar por qué el consumidor vuelve a mostrar los 3 registros con `--from-beginning` y qué habría ocurrido con un suscriptor MQTT]*

## E02 - Puente de MQTT a Kafka en Node-RED

**Estado:** Pendiente

### Artefactos
- [Proyecto Particle Workbench (Argon)](src/E02/)
- [Flujo Node-RED](src/E02/flows.json)

### Evidencias
- ![Montaje físico con identificador G09-2627](evidencias/E02-montaje.jpg)
- ![Flujo y panel Debug en Node-RED](evidencias/E02-debug.png)

### Validacion
- **Registro observado:** `seq = ...`, `offset = ...`
- **Asignación de `seq` y `offset`:** *[Explicar quién asigna cada identificador y por qué sus valores no coinciden]*
- **Efecto de configurar `acks = 0`:** *[Explicar qué cambiaría para el productor al enviar mensajes]*

## E03 - Lectura del tópico con Spark

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E03](src/P4.ipynb)

### Evidencias
- ![Lectura en streaming de la tabla e03](evidencias/E03-lectura.png)

### Validacion
- **Observación seleccionada:** `seq = ...`, `offset = ...`, `event_time = ...`, `kafka_time = ...`
- **Diferencia entre `event_time` y `kafka_time`:** *[Indicar la diferencia observada y a qué etapa del sistema se debe]*
- **Ausencia de registros anteriores en `e03`:** *[Explicar por qué no aparecen los mensajes previos al inicio de la consulta aunque sigan en Kafka]*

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
| `29` | *...* | *...* |
| `30` | *...* | *...* |
| `31` | *...* | *...* |
| `29` | *...* | *...* |

- **Disponibilidad de datos descartados vs. nodo `gate` (P3):** *[Responder si las temperaturas filtradas siguen disponibles para otras consultas en Spark y compararlo con el comportamiento del nodo `gate` en Node-RED]*

## E05 - Promedios en ventanas de 10 s

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E05](src/P4.ipynb)

### Evidencias
- ![Ventanas fijas de 10 s y comprobación](evidencias/E05-ventanas.png)

### Validacion
- **Comprobación manual de una ventana terminada (`[inicio, fin)`):**
  - Lecturas incluidas en `e03` (`seq` y temperaturas): *[Completar]*
  - Media calculada manualmente vs. `avg_temperature` en `e05`: *[Completar]*
- **Número de lecturas por ventana:** *[Indicar cuántas lecturas se esperaban publicando cada 2 s y cuántas aparecen realmente]*
- **Actualización de la última fila:** *[Explicar por qué cambia la última fila de `e05` al volver a ejecutar la consulta]*

## E06 - Promedios en ventanas deslizantes

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E06](src/P4.ipynb)

### Evidencias
- ![Promedios en ventanas deslizantes](evidencias/E06-deslizantes.png)

### Validacion
- **Pertenencia de una lectura a múltiples ventanas:**
  - Lectura seleccionada de `e03`: `seq = ...`, `event_time = ...`
  - Ventana 1 en `e06`: `[..., ...)`
  - Ventana 2 en `e06`: `[..., ...)`
- **Frecuencia de ventanas por minuto:** *[Indicar cuántas ventanas por minuto genera E06 frente a E05]*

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
| `-5` | *...* | *...* |
| `0` | *...* | *...* |
| `25` | *...* | *...* |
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
