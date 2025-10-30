// Archivo generado para inicializar pantalla + LVGL y enviar el valor del TextArea por UART2

#include <Arduino.h>
#include <lvgl.h>
#include "lcd_conf.h"                 // Configuración propia de la librería Waveshare
#include <Waveshare_ST7262_LVGL.h>     // Librería principal (inicializa display, touch y LVGL en segundo core)
#include "ui.h"                        // UI generada por SquareLine Studio

// Ajusta el tamaño si es necesario (generalmente ya está definido en la librería)
#define TFT_WIDTH 800
#define TFT_HEIGHT 480

// --- Configuración UART2 (Serial2) ---
#ifndef UART2_BAUD
#define UART2_BAUD 115200
#endif
// UART pins ESP32-S3
#ifndef UART2_RX_PIN
#define UART2_RX_PIN 44   // ESP_RXD según tu diagrama (GPIO44)
#endif

#ifndef UART2_TX_PIN
#define UART2_TX_PIN 43   // ESP_TXD según tu diagrama (GPIO43)
#endif

// Variables globales para la barra de progreso
int totalCorreas = 0;  // Valor máximo (del TextArea2)

// Función para actualizar la barra de progreso
void actualizarBarraProgreso() {
  if (ui_Proceso && totalCorreas > 0) {
    // Obtener el valor actual del label de cortes
    const char* corteActualTxt = lv_label_get_text(ui_Label5Cortes);
    int corteActual = 0;
    
    // Verificar si el texto es válido y convertir a entero
    if (corteActualTxt && strcmp(corteActualTxt, "-----") != 0 && strcmp(corteActualTxt, "----") != 0) {
      corteActual = atoi(corteActualTxt);
    }
    
    // Calcular el porcentaje (0-100)
    int porcentaje = (corteActual * 100) / totalCorreas;
    
    // Asegurar que esté en el rango válido
    if (porcentaje < 0) porcentaje = 0;
    if (porcentaje > 100) porcentaje = 100;
    
    // Actualizar la barra de progreso
    lv_bar_set_value(ui_Proceso, porcentaje, LV_ANIM_ON);
    
    // Debug info
    Serial.printf("Progreso: %d/%d = %d%%\n", corteActual, totalCorreas, porcentaje);
  }
}

// Callback: cuando se presiona el botón "CONFIRMAR", envía los datos de ambos TextArea por UART2
static void confirmar_button_cb(lv_event_t *e) {
  lv_event_code_t code = lv_event_get_code(e);
  if (code == LV_EVENT_CLICKED) {
    // Obtener texto del primer TextArea (longitud)
    const char *longitud_txt = lv_textarea_get_text(ui_ingreso_de_numero);
    // Obtener texto del segundo TextArea (total de correas)
    const char *correas_txt = lv_textarea_get_text(ui_TextArea2);
    
    // Almacenar el total de correas para la barra de progreso
    if (correas_txt && *correas_txt) {
      totalCorreas = atoi(correas_txt);
      // Reiniciar la barra de progreso
      if (ui_Proceso) {
        lv_bar_set_value(ui_Proceso, 0, LV_ANIM_OFF);
      }
    }
    
    // PRIMERO: Enviar longitud si tiene contenido
    if (longitud_txt && *longitud_txt) {
      char mensaje_longitud[128];
      snprintf(mensaje_longitud, sizeof(mensaje_longitud), "Longitud - %s", longitud_txt);
      
      Serial2.println(mensaje_longitud);   // UART2 físico
      Serial.println(mensaje_longitud);    // Monitor Serie USB
    }
    
    // Delay de 5ms entre envíos
    delay(5);
    
    // SEGUNDO: Enviar cantidad de correas si tiene contenido
    if (correas_txt && *correas_txt) {
      char mensaje_correas[128];
      snprintf(mensaje_correas, sizeof(mensaje_correas), "Corte - %s", correas_txt);
      
      Serial2.println(mensaje_correas);   // UART2 físico
      Serial.println(mensaje_correas);    // Monitor Serie USB
    }
    
    // Ocultar el teclado después de confirmar
    if (ui_Keyboard1) {
      lv_obj_add_flag(ui_Keyboard1, LV_OBJ_FLAG_HIDDEN);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(50);
  Serial.println("Inicializando display, touchscreen y UART2...");

  // Inicializa UART2 (Serial2)
#if (UART2_RX_PIN >= 0) && (UART2_TX_PIN >= 0)
  Serial2.begin(UART2_BAUD, SERIAL_8N1, UART2_RX_PIN, UART2_TX_PIN);
#else
  Serial2.begin(UART2_BAUD);
#endif

  // Inicializa la pantalla y el touch con la configuración de Waveshare
  lcd_init();

  // Bloquea el mutex: las APIs de LVGL no son thread-safe
  lvgl_port_lock(-1);

  // Inicializa la UI generada por SquareLine
  Serial.println("Inicializando UI...");
  ui_init();

  // Asignar callback solo al botón CONFIRMAR para envío de datos
  if (ui_confirmar) {
    lv_obj_add_event_cb(ui_confirmar, confirmar_button_cb, LV_EVENT_CLICKED, NULL);
  }

  // Libera el mutex
  lvgl_port_unlock();
}

void loop() {
  // El manejador LVGL corre en otro core gracias a la librería Waveshare
  // Aquí agregamos la lectura de UART2 para la prueba de loopback
  if (Serial2.available()) {
    String recibido = Serial2.readStringUntil('\n');
    Serial.print("Recibido por UART2: ");
    Serial.println(recibido);

    // Procesar mensaje para actualizar labels
    recibido.trim();
    int sep = recibido.indexOf(" - ");
    if (sep > 0) {
      String tipo = recibido.substring(0, sep);
      String valor = recibido.substring(sep + 3);
      valor.trim();
      
      // Actualizar label cuando recibe "Corte actual - [valor]"
      if (tipo.equalsIgnoreCase("Corte actual")) {
        if (ui_Label5Cortes) {
          lv_label_set_text(ui_Label5Cortes, valor.c_str());
          // ACTUALIZAR LA BARRA DE PROGRESO cada vez que cambia el label
          actualizarBarraProgreso();
        }
      }
      // Mantener compatibilidad con el formato anterior "Corte - [valor]"
      else if (tipo.equalsIgnoreCase("futuro")) {
        if (ui_Label5Cortes) {
          lv_label_set_text(ui_Label5Cortes, valor.c_str());
          // ACTUALIZAR LA BARRA DE PROGRESO cada vez que cambia el label
          actualizarBarraProgreso();
        }
      }
    }
  }
  delay(500);  // Mantén vivo el loop
}
