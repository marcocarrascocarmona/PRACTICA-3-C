# Práctica 3C: Bluetooth Low Energy (BLE) con ESP32

**Asignatura:** Microprocesadores y Sistemas Digitales  
**Universidad:** Universitat Politècnica de Catalunya (UPC)  
**Curso:** 2025-2026  

## Descripción del Proyecto

Este proyecto implementa un **servidor BLE** completo en una placa ESP32 siguiendo los requisitos de la Práctica 3C. 

Se ha desarrollado utilizando **Inteligencia Artificial** como herramienta principal de generación de código, depuración y documentación.

### Características implementadas:
- Servidor BLE con nombre `ESP32-BLE-Lab3`
- Servicio personalizado con UUID específico
- **3 Características**:
  - ADC (lectura + notificaciones automáticas cada 1 segundo)
  - Control de LED (lectura y escritura)
  - JSON (lectura) con información en tiempo real
- Uso correcto del descriptor **BLE2902** para notificaciones
- Mensajes detallados por Monitor Serie

---

## Requisitos

### Hardware
- Placa ESP32 (DevKit, ESP32-S3, etc.)
- Cable USB para programación

### Software
- **Arduino IDE** (recomendado)
- ESP32 Board Package **versión 2.0.17** (estable con BLE)
- App móvil: **nRF Connect** (Nordic Semiconductor)

### Librerías (incluidas en el core ESP32)
- `BLEDevice.h`
- `BLEUtils.h`
- `BLEServer.h`
- `BLE2902.h`

---


---

## Instrucciones de Compilación y Carga

1. Abre el archivo `src/practica3C_BLE.ino` en **Arduino IDE**.
2. Configura la placa:
   - **Herramientas → Placa → ESP32 Dev Module** (o tu variante)
   - **Herramientas → Versión del core ESP32 → 2.0.17**
   - **Herramientas → Partition Scheme → Default 4MB with spiffs**
   - Puerto COM correspondiente
3. Compila (Ctrl+R) y sube el programa (Ctrl+U).
4. Abre el **Monitor Serie** a **115200 baudios**.

---

## Servicios y Características BLE

**Nombre del dispositivo:** `ESP32-BLE-Lab3`

**Servicio UUID:** `4fafc201-1fb5-459e-8fcc-c5c9c331914b`

| Característica | UUID                                 | Propiedades                  | Descripción |
|----------------|--------------------------------------|------------------------------|-----------|
| **ADC**        | `beb5483e-36e1-4688-b7f5-ea07361b26a8` | Read + Notify               | Valor del ADC (GPIO4) + notificaciones cada 1s |
| **LED**        | `7a1c2b10-6f91-4f4e-9a2b-1234567890ab` | Read + Write                | Control del LED integrado (GPIO2). 0x01 = ON, 0x00 = OFF |
| **JSON**       | `9f4b2c88-2d3a-4f7b-8a11-abcdef123456` | Read                        | `{"adc":1234,"led":true,"uptime":45}` |

---

## Resultados

- Conexión y desconexión detectada correctamente.
- Notificaciones automáticas del ADC cada segundo.
- Control del LED funcional tanto por escritura como por lectura.
- Característica JSON actualizada en tiempo real.

**Nota asignada por la IA:** **10.0 / 10** (Iteración 2)

---

## Enlaces Útiles

- [Informe completo (PDF)](informe/informe_v2.pdf)
- [nRF Connect App](https://play.google.com/store/apps/details?id=no.nordicsemi.android.mcp)
- Práctica original - Departament d'Arquitectura de Computadors (UPC)

---

