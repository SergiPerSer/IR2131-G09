**Grupo:** G09
**Identificador:** G09-2627

## E01 - Leer y explorar los datos

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E01](src/P5.ipynb)

### Validacion
- **Registros y particiones de `datos`:**
- **Tipo deducido por Spark para `altitud`:**
- **Mínimos imposibles en `describe()` y por qué:**

## E02 - Seleccionar, filtrar y ordenar

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E02](src/P5.ipynb)

### Validacion
- **Número de estaciones distintas:**
- **10 lecturas con más viento medio (`wind_speed`) y sus estaciones:**
- **Comprobación de los minutos en sus horas (intervalos de 10 min):**
- **Lecturas de `c05m040e15` por encima de 30 °C:**

## E03 - Crear columnas

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E03](src/P5.ipynb)

### Validacion
- **Lecturas por nivel de viento:**
  - `CALMA`:
  - `FLOJO`:
  - `MODERADO`:
  - `FUERTE`:
- **Efecto de invertir el orden de las condiciones en `F.when` (empezando por `wind_speed < 40`):**

## E04 - Limpiar los datos

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E04](src/P5.ipynb)

### Validacion
- **Filas eliminadas en total y cuántas por estar repetidas:**
- **Lecturas en `limpio` con `temp_current == 0` y con `prec < 0`:**
- **¿Son errores y por qué no se pueden quitar con un filtro simple como el de la humedad?:**

## E05 - Resumen por estación

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E05](src/P5.ipynb)

### Validacion
- **Estación con viento medio más alto y ubicación:**
- **Por qué `viento_max` es mucho mayor que `viento_medio`:**
- **Estación con más lecturas con lluvia:**
- **Cambio (`# E05 cambio` — lecturas con `prec >= 1` mm):**
  - **¿Sigue la misma estación en primer lugar?:**
  - **Estación que pierde más puestos en `lecturas_lluvia` y qué indica sobre sus lecturas de poca lluvia:**

## E06 - Agrupar por tiempo

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E06](src/P5.ipynb)

### Validacion
- **Estación y mes con mayor precipitación acumulada (`prec_total`):**
- **Totales negativos (`prec_total < 0`) y estación correspondiente:**
- **Tres horas más calientes:**

## E07 - Unir tablas

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E07](src/P5.ipynb)

### Validacion
- **Relación entre altitud y temperatura (y posibles excepciones por comarca):**
- **Efecto de usar `how="left"` con `estaciones` a la izquierda y en qué caso cambiaría el resultado:**

## E08 - Spark SQL

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E08](src/P5.ipynb)

### Validacion
- **Comparación entre `mensual` y `mensual_sql`:**
- **Días en `extremo` (`> 80` km/h) y estaciones correspondientes:**
- **Filas obtenidas con `SELECT DISTINCT station_id, fecha, wind_speed` y por qué hay días repetidos:**
- **Cambio (`# E08 cambio` — bajar umbral a `60` km/h):**
  - **Número de días y estaciones resultantes:**
  - **¿Crece el número de días en la misma proporción (25 %) y por qué?:**

## E09 - Día de más lluvia de cada estación

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E09](src/P5.ipynb)

### Validacion
- **Número de filas de `dia_max` y qué ocurriría en caso de empate en el máximo:**
- **Estación y día donde no coinciden `prec_dia` y `prec_accum_max`, y cuál es más fiable (relación con E04 y E06):**
- **Estaciones en `contexto` con más del 70 % de la lluvia del mes en un solo día y relación con `lecturas_lluvia`:**
- **Cambio (`# E09 cambio` — elegir máximo por `prec_accum_max`):**
  - **Estaciones en las que cambia el día y por qué solo en esas:**

## E10 - Parquet y plan de ejecución

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E10](src/P5.ipynb)

### Validacion
- **Número de carpetas `station_id=...` creadas:**
- **Tiempos de ejecución (CSV vs. Parquet):**
- **Significado de `PartitionFilters` y `ReadSchema` en el plan de ejecución y por qué Parquet lee menos datos:**

## E11 - Informe por estación

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E11](src/P5.ipynb)

### Validacion
- **Número de estaciones por perfil (`FRIA`, `CALUROSA`, `TEMPLADA`):**
- **Estación con más horas de viento fuerte y estación con más niebla (y coherencia con su ubicación):**
- **Comparación entre `perfil` y `temp_media` (¿hay alguna estación `TEMPLADA` más fría de media que alguna `FRIA` y por qué?):**
- **Sustitución de $T_d$ en $|T - T_d| < 0.5$: condición equivalente sobre la humedad (`RH`) y necesidad de `RH > 95`:**
- **Cambio (`# E11 cambio` — subir umbral de `FRIA` a `35` días de helada):**
  - **Estaciones que cambian de perfil, nuevo perfil asignado y por qué no pasan todas al mismo:**

## E12 - Visualizaciones con matplotlib

**Estado:** Pendiente

### Artefactos
- [Notebook, sección E12](src/P5.ipynb)

### Validacion

| Gráfica | Ejercicio de origen | Filas convertidas a pandas | Justificación del tipo de gráfica |
| :--- | :--- | :--- | :--- |
| `E12-G1` | | | |
| `E12-G2` | | | |
| `E12-G3` | | | |

---

### Contribuciones del grupo

| Integrante | Contribución principal |
| :--- | :--- |
| *Sergi Pérez Serra* | *Por completar* |
| *Luis Cobos Pérez* | *Por completar* |

Declaramos que hemos realizado, ejecutado y comprobado el código y las evidencias de este cuaderno de campo. Hemos declarado en IA.md cualquier uso de IA generativa. Todos los integrantes comprendemos el funcionamiento de la solución que entregamos.
