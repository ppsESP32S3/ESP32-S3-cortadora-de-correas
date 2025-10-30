# ESP32-S3 Cortadora de Correas

Proyecto de control de cortadora de correas usando ESP32-S3 con pantalla táctil Waveshare y LVGL.

## Características

- **Pantalla táctil 7"** con soporte Waveshare
- **Interfaz gráfica** generada con SquareLine Studio
- **Comunicación UART2** para control de dispositivos externos
- **Barra de progreso** dinámica
- **Entrada de datos** mediante TextArea
- **Multi-core** procesamiento en segundo core del ESP32-S3

## Hardware

- **Microcontrolador**: ESP32-S3
- **Pantalla**: Waveshare 7" LCD Touch (800x480)
- **UART2 Pins**:
  - RX: GPIO44
  - TX: GPIO43
  
## Software Requerido

- Arduino IDE o PlatformIO
- Librerías:
  - Waveshare_ST7262_LVGL
  - LVGL
  - Arduino

## Estructura del Proyecto

- `prueba2.ino` - Código principal
- `ui/` - Archivos generados por SquareLine Studio
- `lcd_conf.h` - Configuración de la pantalla
- `CMakeLists.txt` - Configuración de compilación

## Instalación

1. Clone el repositorio
2. Abra en Arduino IDE o PlatformIO
3. Configure las librerías necesarias
4. Compile y cargue en el ESP32-S3

## Funcionalidades

- Entrada de longitud y cantidad de correas
- Envío de datos por UART2
- Recepción de datos de actualización de progreso
- Visualización de estado actual en tiempo real

## Autor

ppsESP32S3

## Licencia

MIT
