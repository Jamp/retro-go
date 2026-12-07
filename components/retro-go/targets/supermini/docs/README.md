# Retro-Go en ESP32-S3 SuperMini

Placa: ESP32-S3 SuperMini con chip ESP32-S3FH4R2 (4 MB de flash, 2 MB de PSRAM quad).
Apps: `launcher` y `retro-core` (NES, Game Boy, Game Boy Color, Master System, Game Gear, PC Engine, Game & Watch).

## Cableado

| Función | GPIO | Ubicación en la placa |
|---|---|---|
| Pantalla SCL (SCLK) | 12 | lateral |
| Pantalla SDA (MOSI) | 11 | lateral |
| Pantalla CS | 10 | lateral |
| Pantalla DC | 9 | lateral |
| Pantalla RES | 13 | lateral |
| Pantalla BLK | 8 | lateral |
| SD CS | 14 | trasera |
| SD MOSI | 15 | trasera |
| SD CLK | 16 | trasera |
| SD MISO | 17 | trasera |
| Arriba / Abajo / Izquierda / Derecha | 4 / 5 / 6 / 7 | lateral |
| A / B | 18 / 21 | trasera |
| Start / Select | 33 / 34 | trasera |
| Menu / Option | 35 / 36 | trasera |
| MAX98357 DIN | 2 | lateral |
| MAX98357 BCLK | 38 | trasera |
| MAX98357 LRC | 47 | trasera |
| Batería (divisor) | 1 | lateral |

- Los botones conectan el GPIO a GND; el firmware activa los pull-up internos.
- Pantalla y SD van en buses SPI separados (SPI2 y SPI3); no se comparten pines.
- Pantalla y módulo SD se alimentan de 3V3; el amplificador, directamente de la batería.

## Audio: MAX98357

| MAX98357 | Conexión |
|---|---|
| VIN | B+ después del interruptor (admite de 2,5 V a 5,5 V) |
| GND | GND |
| DIN | GPIO2 |
| BCLK | GPIO38 |
| LRC | GPIO47 |
| GAIN | sin conectar (9 dB) |
| SD | sin conectar (los módulos traen la resistencia que selecciona la mezcla (L+R)/2) |
| + / − | altavoz de 8 Ω |

- El volumen se ajusta desde el menú de retro-go.
- Si suena demasiado alto o distorsiona, GAIN a VIN baja la ganancia a 6 dB.

## Batería

- LiPo a los pads B+ y B− de la cara trasera (cargador integrado; puente BOOST para cargar a 300 mA).
- Divisor: B+ ──[100 kΩ]──┬──[100 kΩ]── GND, con el punto medio a GPIO1 y 0,1 µF en paralelo con la resistencia inferior.
- El porcentaje se calcula entre 3,5 V y 4,2 V.

## Compilar y grabar

```
. ~/esp/esp-idf/export.sh
python rg_tool.py --target=supermini release
esptool.py --chip esp32s3 write_flash 0x0 retro-go_<versión>_supermini.img
```

Si la placa no entra en modo de grabación: mantener BOOT, pulsar RST y soltar BOOT.

## Ajustes de pantalla (config.h)

- Imagen girada o en espejo: probar `RG_SCREEN_ROTATION` de 0 a 7.
- Rojo y azul intercambiados: alternar `RG_SCREEN_RGB_BGR`.
- Colores en negativo (panel IPS): cambiar `0x20` por `0x21` en `RG_SCREEN_INIT()`.
- Artefactos en pantalla: bajar `RG_SCREEN_SPEED` a `SPI_MASTER_FREQ_40M`.
