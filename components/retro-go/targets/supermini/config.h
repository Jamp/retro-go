// ESP32-S3 SuperMini (ESP32-S3FH4R2: 4 MB de flash, 2 MB de PSRAM quad)
// Pantalla ST7789 2,4" 320x240 de 8 pines, SD por SPI y audio PDM con filtro RC hacia un amplificador PAM.
#define RG_TARGET_NAME              "SUPERMINI"

// Storage: bus SPI3 propio para que la SD no compita con la pantalla
#define RG_STORAGE_ROOT             "/sd"
#define RG_STORAGE_SDSPI_HOST       SPI3_HOST
#define RG_STORAGE_SDSPI_SPEED      SDMMC_FREQ_DEFAULT

// Audio: amplificador MAX98357 por I2S (el ESP32-S3 no tiene DAC interno)
#define RG_AUDIO_USE_INT_DAC        0   // 0 = Disable, 1 = GPIO25, 2 = GPIO26, 3 = Both
#define RG_AUDIO_USE_EXT_DAC        1   // 0 = Disable, 1 = Enable

// Video: SPI2 en sus pines IOMUX (9-13) para admitir 80 MHz
#define RG_SCREEN_DRIVER            0   // 0 = ILI9341/ST7789
#define RG_SCREEN_HOST              SPI2_HOST
#define RG_SCREEN_SPEED             SPI_MASTER_FREQ_80M // Si aparecen artefactos: SPI_MASTER_FREQ_40M
#define RG_SCREEN_BACKLIGHT         1
#define RG_SCREEN_WIDTH             320
#define RG_SCREEN_HEIGHT            240
#define RG_SCREEN_ROTATE            0
// MADCTL = (RG_SCREEN_RGB_BGR ? 0x08 : 0) | (RG_SCREEN_ROTATION << 5).
// Si la imagen sale girada o en espejo, probar RG_SCREEN_ROTATION de 0 a 7; si rojo y azul salen cambiados, alternar RG_SCREEN_RGB_BGR.
#define RG_SCREEN_ROTATION          1
#define RG_SCREEN_RGB_BGR           0
#define RG_SCREEN_VISIBLE_AREA      {0, 0, 0, 0} // Left, Top, Right, Bottom
#define RG_SCREEN_SAFE_AREA         {0, 0, 0, 0} // Left, Top, Right, Bottom
// El driver ya envía reset, COLMOD (RGB565), MADCTL, sleep out y display on; la ST7789 arranca con valores válidos.
// Paneles IPS necesitan la inversión activada: si los colores salen en negativo, cambiar 0x20 (INVOFF) por 0x21 (INVON).
#define RG_SCREEN_INIT()                                                                                         \
    ILI9341_CMD(0x20);                       /* Display Inversion Off */                                         \
    ILI9341_CMD(0x13);                       /* Normal Display Mode On */

// Input
// Refer to rg_input.h to see all available RG_KEY_* and RG_GAMEPAD_*_MAP types
#define RG_GAMEPAD_GPIO_MAP {\
    {RG_KEY_UP,     .num = GPIO_NUM_4,  .pullup = 1, .level = 0},\
    {RG_KEY_DOWN,   .num = GPIO_NUM_5,  .pullup = 1, .level = 0},\
    {RG_KEY_LEFT,   .num = GPIO_NUM_6,  .pullup = 1, .level = 0},\
    {RG_KEY_RIGHT,  .num = GPIO_NUM_7,  .pullup = 1, .level = 0},\
    {RG_KEY_A,      .num = GPIO_NUM_18, .pullup = 1, .level = 0},\
    {RG_KEY_B,      .num = GPIO_NUM_21, .pullup = 1, .level = 0},\
    {RG_KEY_START,  .num = GPIO_NUM_33, .pullup = 1, .level = 0},\
    {RG_KEY_SELECT, .num = GPIO_NUM_34, .pullup = 1, .level = 0},\
    {RG_KEY_MENU,   .num = GPIO_NUM_35, .pullup = 1, .level = 0},\
    {RG_KEY_OPTION, .num = GPIO_NUM_36, .pullup = 1, .level = 0},\
}

// Battery: divisor 100k/100k (V_pin = V_bat / 2). Bajo 3,5 V el LDO de 3,3 V de la placa pierde regulación.
#define RG_BATTERY_DRIVER           1
#define RG_BATTERY_ADC_UNIT         ADC_UNIT_1
#define RG_BATTERY_ADC_CHANNEL      ADC_CHANNEL_0   // GPIO1
#define RG_BATTERY_CALC_PERCENT(raw) (((raw) * 2.f - 3500.f) / (4200.f - 3500.f) * 100.f)
#define RG_BATTERY_CALC_VOLTAGE(raw) ((raw) * 2.f * 0.001f)

// SPI Display
#define RG_GPIO_LCD_MISO            GPIO_NUM_NC
#define RG_GPIO_LCD_MOSI            GPIO_NUM_11
#define RG_GPIO_LCD_CLK             GPIO_NUM_12
#define RG_GPIO_LCD_CS              GPIO_NUM_10
#define RG_GPIO_LCD_DC              GPIO_NUM_9
#define RG_GPIO_LCD_BCKL            GPIO_NUM_8
#define RG_GPIO_LCD_RST             GPIO_NUM_13

// SPI SD Card
#define RG_GPIO_SDSPI_MISO          GPIO_NUM_17
#define RG_GPIO_SDSPI_MOSI          GPIO_NUM_15
#define RG_GPIO_SDSPI_CLK           GPIO_NUM_16
#define RG_GPIO_SDSPI_CS            GPIO_NUM_14

// MAX98357: BCLK, LRC y DIN
#define RG_GPIO_SND_I2S_BCK         GPIO_NUM_38
#define RG_GPIO_SND_I2S_WS          GPIO_NUM_47
#define RG_GPIO_SND_I2S_DATA        GPIO_NUM_2
