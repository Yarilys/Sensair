# SensAir 🌡️

**Sistema de monitoreo de condiciones ambientales interiores mediante Arduino.**

## Descripción
SensAir es un proyecto desarrollado con Arduino que permite monitorear algunas condiciones ambientales de espacios interiores mediante sensores electrónicos.

El sistema registra la temperatura, la humedad relativa y la intensidad de luz del entorno. Los datos obtenidos se presentan en una pantalla OLED junto con una clasificación del estado de cada variable.

Además, incorpora un indicador LED que se activa cuando se detectan condiciones consideradas críticas según los rangos establecidos para el proyecto.

## Objetivo general
Desarrollar un sistema electrónico de monitoreo ambiental que permita observar y visualizar las condiciones de temperatura, humedad relativa e iluminación de un espacio interior.

## Componentes utilizados
- Arduino Uno R3.
- Grove Base Shield.
- Sensor Grove Temperature & Humidity (DHT20).
- Sensor de luz Grove.
- Pantalla OLED I2C SSD1315 de 128 × 64 píxeles.
- Módulo LED Grove.

## Funcionamiento
El sistema realiza las siguientes tareas:

1. Lee la temperatura y la humedad relativa mediante el sensor DHT20.
2. Mide la intensidad de luz utilizando el sensor analógico conectado al pin A3.
3. Clasifica las mediciones de acuerdo con los rangos definidos para el proyecto.
4. Presenta los valores y sus respectivos estados en la pantalla OLED.
5. Activa el LED conectado al pin D6 cuando se detecta una condición crítica de temperatura o humedad.

Las mediciones se actualizan mediante una programación basada en `millis()`, evitando depender de pausas prolongadas con `delay()`.

## Tecnologías y bibliotecas
- Arduino IDE.
- Lenguaje C/C++ para Arduino.
- Wire.
- U8g2.
- Grove Temperature And Humidity Sensor (Seeed Studio).

## Alcance y limitaciones
SensAir está diseñado para monitorear temperatura, humedad relativa e iluminación. No mide directamente la calidad del aire ni detecta partículas, alérgenos, moho u otros contaminantes.

Los rangos de clasificación utilizados son criterios definidos para el funcionamiento de este prototipo y no constituyen límites médicos ni diagnósticos ambientales.

## Autora
Yarilys Cabrera Báez

Proyecto académico desarrollado como parte de las actividades formativas del ITLA.
