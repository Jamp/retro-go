# This file is injected late into rg_tool.py, you can run arbitrary python code here
# For example override python variables or set environment variables with os.putenv

# Espressif chip in the device
IDF_TARGET = "esp32s3"
# .fw file format, if supported by the device
FW_FORMAT = "none"
# retro-core incluye NES, GB, GBC, SMS, GG, PCE y G&W; con 4 MB de flash no hace falta nada más
DEFAULT_APPS = "launcher retro-core"
# Con ESP-IDF 5.3 launcher.bin ocupa ~1.048.384 bytes: la partición por defecto de 1 MB solo deja 192 bytes libres.
# 2 x 1,5 MB + 64 KB de cabecera caben en los 4 MB de flash.
PROJECT_APPS["launcher"][2] = 1536 * 1024
PROJECT_APPS["retro-core"][2] = 1536 * 1024
