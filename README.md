<div align="center">

<img width="1023" height="346" alt="Image" src="https://github.com/user-attachments/assets/4361bb77-5b93-4c72-9c91-a2584c867ab7" />

<br>

![ESP32](https://img.shields.io/badge/ESP32-DevKit%20V1-blue)
![Arduino](https://img.shields.io/badge/Arduino-IDE-green)
![License](https://img.shields.io/badge/License-MIT-yellow)
![Version](https://img.shields.io/badge/Version-1.0-red)

<br>

**Transforma tu ESP32 en un monitor profesional de redes WiFi**

</div>

---

## 📊 Estadísticas del Proyecto

<div align="center">

![GitHub last commit](https://img.shields.io/github/last-commit/Pacheco55/WiFi-Monitor-ESP32?color=orange)
![GitHub issues](https://img.shields.io/github/issues/Pacheco55/WiFi-Monitor-ESP32?color=yellow)
![GitHub stars](https://img.shields.io/github/stars/Pacheco55/WiFi-Monitor-ESP32?style=social)

<br>

<img width="245" height="192" alt="Image" src="https://github.com/user-attachments/assets/25fc9e98-ae10-4e9d-984f-46ac1805f882" />

</div>

---

## 📋 Tabla de Contenidos

- [Características](#-características)
- [Instalación](#-instalación)
- [Uso](#-uso)
- [Tecnologías](#-tecnologías)
- [Contribución](#-contribución)
- [Contacto](#-contacto)
- [Licencia](#-licencia)

---

## ✨ Características

- 🔍 **Escaneo avanzado**: Canales 1-13, redes ocultas, análisis de señal RSSI
- 🎯 **Filtrado inteligente**: Por ESSID, BSSID, seguridad y canal
- 📊 **Reportes detallados**: Información completa con clasificación de calidad
- ⚙️ **Configuración flexible**: Intervalos personalizables y menú interactivo
- 📱 **Interfaz serial**: Control total desde el monitor serie

---

## 📦 Instalación

### Requisitos Previos

**Hardware**: ESP32 DevKit V1 + Cable Micro-USB  
**Software**: Arduino IDE 2.0+ + Drivers CP210x/CH340

### Configuración Rápida

```bash
# Configurar URLs adicionales en Arduino IDE
https://dl.espressif.com/dl/package_esp32_index.json

# Instalar board ESP32
Tools → Board → Boards Manager → "ESP32" → Install

# Seleccionar placa
Tools → Board → ESP32 Arduino → ESP32 Dev Module
Tools → Port → [Tu puerto COM/USB]
Tools → Upload Speed → 115200
```

### Carga del Código

1. Copia el código principal
2. Verifica y sube al ESP32
3. Abre Monitor Serial (115200 baud)
4. Presiona ENTER para acceder al menú

---

## 🎮 Uso

### Comandos Principales

```
<<< MONITOR WiFi PIXELBITS >>>

1-5: Activar/desactivar filtros
e: Seguir ESSID específico
b: Seguir BSSID específico  
s: Filtrar por seguridad
c: Monitorear canal específico
x: Desactivar seguimiento
t: Cambiar intervalo
l: Limpiar lista
r: Reset completo
m: Modo monitor
```

### Ejemplo de Salida

```
--- REPORTE WiFi 45s ---
Total:8 Pkt:1247 Filt:892

>>> 1. ESSID:MiRed_5G MAC:AA:BB:CC:DD:EE:FF Sec:ENC Ch:11 RSSI:-45(Ex) x23
2. ESSID:WiFi_Casa MAC:11:22:33:44:55:66 Sec:ENC Ch:6 RSSI:-67(Good) x15
```

---

## 🛠️ Tecnologías

![Arduino](https://img.shields.io/badge/Arduino-IDE-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![ESP32](https://img.shields.io/badge/ESP32-DevKit-000000?style=for-the-badge&logo=espressif&logoColor=white)
![C++](https://img.shields.io/badge/C++-Embedded-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)


---

## 🤝 Contribución

¡Las contribuciones son bienvenidas! Sigue estos pasos:

1. Haz Fork del proyecto
2. Crea una rama feature (`git checkout -b feature/AmazingFeature`)
3. Commit cambios (`git commit -m 'Add AmazingFeature'`)
4. Push a la rama (`git push origin feature/AmazingFeature`)
5. Abre un Pull Request

---

## 🌐 Contacto

<div align="center">

**PIXELBITS Studios** - *Innovación en tecnología embebida*

[![YouTube](https://img.shields.io/badge/YouTube-FF0000?style=for-the-badge&logo=youtube&logoColor=white)](https://www.youtube.com/channel/UCkLUjIeYTECtigFdcQjWu5Q)
[![Twitter](https://img.shields.io/badge/Twitter-1DA1F2?style=for-the-badge&logo=twitter&logoColor=white)](https://x.com/pixelbitstud)
[![Twitch](https://img.shields.io/badge/Twitch-9146FF?style=for-the-badge&logo=twitch&logoColor=white)](https://www.twitch.tv/pixelbits_studio/about)
[![Email](https://img.shields.io/badge/Email-D14836?style=for-the-badge&logo=gmail&logoColor=white)](mailto:info@pixelbits.studio)

</div>

---

## 📜 Licencia

Este proyecto está bajo la Licencia MIT. Ver [LICENSE](LICENSE) para detalles.

[![License](https://img.shields.io/badge/Licencia-MIT-green.svg?style=for-the-badge)](https://opensource.org/licenses/MIT)

---

<div align="center">

### **Hecho con 👽 por PIXELBITS Studios**

**WiFi Monitor ESP32 - Porque conocer tu entorno es el primer paso hacia la seguridad.**

[![Repository Views](https://komarev.com/ghpvc/?username=pixelbits-opera-num&color=00ff41&style=flat-square&label=Visitas+de+otros+Mundos)](https://github.com/Pacheco55/WiFi-Monitor-ESP32)


</div>
