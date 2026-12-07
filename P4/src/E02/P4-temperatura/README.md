# P3-E05-temperatura

Proyecto de Particle Workbench para el Codigo 9 de la Practica 3 (IR2131):
publicacion de temperaturas en el broker Mosquitto de la Practica 2, con
secuencias de prueba mediante la funcion "test".

1. Iniciad sesion en la extension: Ctrl+Mayus+P > "Particle: Login".
2. Descomprimid el proyecto en una ruta sin espacios (por ejemplo,
   C:\IR2131\P3-E05-temperatura) y abrid la carpeta (File > Open Folder).
3. Target > Configure for device: argon, Device OS 6.4.1 y vuestro Argon.
   La primera vez, instalad la toolchain cuando Workbench lo pida.
4. Poned en BROKER_HOST la IPv4 publica de la instancia de P2 y cambiad el
   grupo en GROUP_ID y en el topico.
5. Conectad el sensor de temperatura y humedad al puerto D2.
6. Compile > Local compile.
7. Conectad el Argon por USB y Flash > Local flash.

La carpeta lib/ contiene las librerias MQTT 0.4.32 y
Grove_Temperature_And_Humidity_Sensor 1.0.7: no hace falta instalarlas.
En la del sensor, la funcion DHT::read() mide la duracion de los pulsos con
System.ticks(); la original dependia de la velocidad del procesador y no
leia bien el DHT11 en el Argon con Device OS 6. No la sustituyais con
"Install library".
