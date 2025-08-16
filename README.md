# WiFi Monitor ESP32 - PIXELBITS Edition

![ESP32](https://img.shields.io/badge/ESP32-DevKit%20V1-blue)
![Arduino](https://img.shields.io/badge/Arduino-IDE-green)
![License](https://img.shields.io/badge/License-MIT-yellow)
![Version](https://img.shields.io/badge/Version-1.0-red)

**La herramienta definitiva para monitoreo profesional de redes WiFi con ESP32**

*Una potente herramienta de análisis de redes WiFi desarrollada por PIXELBITS Studios que transforma tu ESP32 en un monitor profesional de redes inalámbricas.*

---

## **¿Por qué WiFi Monitor ESP32?**

En un mundo cada vez más conectado, **entender tu entorno WiFi es crucial**. Ya seas un profesional de ciberseguridad, administrador de redes, o simplemente un entusiasta de la tecnología, esta herramienta te proporciona **visibilidad completa** de todas las redes WiFi en tu área.

### **Características Destacadas**

**Detección Avanzada**
Escaneo automático de canales 1-13, captura en tiempo real de beacons WiFi, detección de redes ocultas y análisis de fortaleza de señal (RSSI).

**Filtrado Inteligente**
Filtros personalizables por ESSID, BSSID, seguridad y canal. Incluye modo seguimiento para redes específicas, clasificación automática por intensidad de señal y limpieza automática de redes antiguas.

**Reportes Detallados**
Información completa de cada red detectada con contadores de paquetes capturados, timestamps de última detección y clasificación de calidad de señal (Excelente/Buena/Débil).

**Configuración Flexible**
Intervalos de reporte configurables (100ms - 60s), activación/desactivación de campos específicos, reset completo del sistema e interfaz de menú interactiva.

---

## **Especificaciones Técnicas**

### **Hardware Requerido**

**ESP32 DevKit V1** (Recomendado), Cable Micro-USB, Computadora con Arduino IDE

### **Software y Dependencias**

#### **Arduino IDE Setup**

**Paso 1: Descargar Arduino IDE** (Versión 2.0 o superior)
[Descarga oficial](https://www.arduino.cc/en/software)

**Paso 2: Instalar soporte para ESP32**
```
File → Preferences → Additional Board Manager URLs:
https://dl.espressif.com/dl/package_esp32_index.json
```

**Paso 3: Instalar Board Package**
```
Tools → Board → Boards Manager → Buscar "ESP32" → Install
```

#### **Bibliotecas Necesarias**

Las siguientes bibliotecas vienen incluidas con el ESP32 core: `esp_wifi.h` para control de WiFi de bajo nivel y `WiFi.h` como biblioteca WiFi estándar.

#### **Drivers ESP32 DevKit V1**

**Para Windows:**
[CP210x USB Driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers) y [CH340 Driver](https://sparks.gogo.co.nz/ch340.html) como alternativo.

**Para macOS:**
[CP210x macOS Driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers)

**Para Linux:**
Los drivers suelen estar incluidos. Si necesitas instalar:
```bash
sudo apt-get install dkms
```

---

## **Instalación Rápida**

### **Paso 1: Preparar el entorno**

Instala Arduino IDE y drivers, configura el soporte para ESP32 y conecta tu ESP32 DevKit V1.

### **Paso 2: Configurar la placa**

```
Tools → Board → ESP32 Arduino → ESP32 Dev Module
Tools → Port → [Selecciona tu puerto COM/USB]
Tools → Upload Speed → 115200
```

### **Paso 3: Cargar el código**

Copia el código del archivo principal, verifica y sube al ESP32, abre el Monitor Serial (115200 baud).

### **Paso 4: ¡Disfruta!**

Presiona ENTER en el monitor serial para acceder al menú y comenzar el monitoreo.

---

## **Guía de Uso**

### **Interfaz de Menú**

```
<<< MONITOR WiFi PIXELBITS >>>

Filtros: 1.ESSID[X] 2.BSSID[X] 3.Seg[X] 4.Ch[X] 5.RSSI[X]
Foco: e=ESSID b=BSSID s=Seg c=Canal x=Off
Config: t=Tiempo(3000ms) l=Limpiar r=Reset h=Menu m=Monitor
```

### **Comandos Principales**

**1-5**: Activar/desactivar filtros de visualización

**e**: Seguir ESSID específico

**b**: Seguir BSSID específico

**s**: Filtrar por tipo de seguridad (ENC/OPN)

**c**: Monitorear canal específico

**x**: Desactivar seguimiento

**t**: Cambiar intervalo de reporte

**l**: Limpiar lista de redes

**r**: Reset completo

**m**: Volver al modo monitor

### **Ejemplo de Salida**

```
--- REPORTE WiFi 45s ---
Total:8 Pkt:1247 Filt:892

>>> 1. ESSID:MiRed_5G MAC:AA:BB:CC:DD:EE:FF Sec:ENC Ch:11 RSSI:-45(Ex) x23
2. ESSID:WiFi_Casa MAC:11:22:33:44:55:66 Sec:ENC Ch:6 RSSI:-67(Good) x15
3. ESSID:[HIDDEN] MAC:99:88:77:66:55:44 Sec:ENC Ch:1 RSSI:-78(Weak) x8
```

---

## **Resolución de Problemas**

### **Problemas Comunes**

**ESP32 no detectado:**
Verifica drivers instalados, prueba diferentes cables USB y presiona el botón BOOT al subir código.

**Compilación falla:**
Asegúrate de tener el ESP32 core actualizado y verifica la selección de placa correcta.

**No detecta redes:**
Verifica que el módulo WiFi funcione, prueba en diferentes ubicaciones y revisa la alimentación del ESP32.

---

## **Casos de Uso**

### **Profesionales IT**

Auditorías de seguridad WiFi, análisis de cobertura de red, detección de redes no autorizadas y troubleshooting de conectividad.

### **Entusiastas de la Seguridad**

Pentesting WiFi, investigación de redes, análisis de entorno inalámbrico y educación en seguridad.

### **Administradores de Red**

Monitoreo de infraestructura, análisis de interferencias, optimización de canales e inventario de dispositivos.

---

## **Características Técnicas Avanzadas**

**Modo Promiscuo**: Captura todos los frames WiFi sin asociarse

**Auto Channel Hopping**: Escaneo automático de todos los canales

**Memory Management**: Gestión eficiente de memoria con límite de 20 redes

**Real-time Processing**: Procesamiento en tiempo real de paquetes

**Signal Classification**: Clasificación automática de calidad de señal

---

## **Consideraciones Legales**

**IMPORTANTE**: Esta herramienta está diseñada para uso educativo y de investigación, auditorías autorizadas de seguridad y análisis de tu propia infraestructura de red.

**Úsala responsablemente y respeta las leyes locales sobre monitoreo de redes.**

---

## **Soporte**

¿Necesitas ayuda? ¡Estamos aquí para ti!

**Reportar Bugs**: Abre un issue en GitHub

**Sugerencias**: Discussions en el repositorio

**Contacto**: info@pixelbits.studio

---

## **Créditos**

### **Desarrollo Principal**

**PIXELBITS Studios**
*Innovación en tecnología embebida*
*Especialistas en IoT y sistemas de monitoreo*

### **Lead Developer**

**Pacheco 55**
*Arquitecto de software y especialista en ESP32*
*Experto en protocolos de comunicación inalámbrica*

---

## **Licencia**

Este proyecto está licenciado bajo la Licencia MIT - ver el archivo [LICENSE](LICENSE) para más detalles.

---

## **¡Apóyanos!**

Si este proyecto te ha sido útil:

Dale una estrella al repositorio, compártelo con otros developers, déjanos tus comentarios y contribuye al proyecto.

---

<div align="center">

### **Hecho con amor por PIXELBITS Studios**

*Transformando ideas en código, un ESP32 a la vez.*

**[Instagram](https://www.instagram.com/pixelbits_studios/) | [YouTube](https://www.youtube.com/channel/UCkLUjIeYTECtigFdcQjWu5Q) | [Twitter](https://x.com/pixelbitstud) | [Twitch](https://www.twitch.tv/pixelbits_studio/about)**

---

*WiFi Monitor ESP32 - Porque conocer tu entorno es el primer paso hacia la seguridad.*

</div>
