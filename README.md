# Sistema-Embebido
# Sistema de Riego Inteligente Automatizado

> Sistema de riego automático basado en Arduino y sensor de humedad FC-28. Activa una bomba de agua cuando el suelo está seco.

---

## Descripción

El riego manual de plantas domésticas frecuentemente resulta en olvido o desperdicio de agua. Este proyecto presenta un sistema de riego automático que monitorea continuamente la humedad del suelo y activa una bomba de agua únicamente cuando la lectura supera el umbral de sequedad (700), garantizando el cuidado eficiente de las plantas sin intervención humana.

Según la FAO, las pérdidas de agua en sistemas de riego tradicionales superan el 50% debido a distribución ineficiente. Este sistema embebido de bajo costo resuelve ese problema de forma autónoma y verificable.

---

## Problemática abordada

El riego manual presenta dos problemas principales:
- **Olvido:** las plantas se secan por falta de atención
- **Desperdicio:** el riego excesivo sin criterio desperdicia agua

Un sistema embebido permite automatizar el riego basándose en mediciones objetivas del suelo, eliminando la dependencia de la memoria o percepción del usuario.

---

## Lista de componentes

| Componente | Cantidad | Función |
|---|---|---|
| Arduino UNO | 1 | Microcontrolador principal |
| Sensor de humedad FC-28 | 1 | Mide la humedad del suelo |
| Módulo relé 5V (SRD-05VDC-SL-C) | 1 | Controla la bomba |
| Mini bomba de agua 5V | 1 | Ejecuta el riego |
| LED verde | 1 | Indica suelo húmedo |
| Resistencia 220Ω | 1 | Protege el LED |
| Protoboard | 1 | Montaje del circuito |
| Manguera transparente | 1 | Conduce el agua |
| Cables dupont | varios | Conexiones |

---

## Diagrama de conexiones

| Componente | Pin Arduino |
|---|---|
| Sensor FC-28 (AO) | A0 |
| LED verde (+) | Pin 4 |
| Módulo Relé (IN) | Pin 12 |
| FC-28 (VCC) | 5V |
| FC-28 (GND) | GND |
| Relé (VCC) | 5V |
| Relé (GND) | GND |
| LED verde (−) | GND |

### Conexiones del relé con la bomba
| Terminal relé | Conecta a |
|---|---|
| COM | Cable rojo de la bomba |
| NO | 5V Arduino |
| — | Cable negro bomba → GND |

---

## Lógica del sistema

```
Lectura > 700  →  Suelo SECO   →  Bomba ON  + LED apagado
Lectura ≤ 700  →  Suelo HÚMEDO →  Bomba OFF + LED encendido
```

El sensor FC-28 entrega valores entre 0 y 1023:
- **0** = suelo muy húmedo
- **1023** = suelo muy seco

---

## Código fuente

```cpp
// --- Pin definitions ---
const int PIN_SENSOR = A0;  // FC-28 soil moisture sensor
const int PIN_GREEN  = 4;   // Green LED -> moist soil
const int PIN_RELAY  = 12;  // Relay -> controls water pump

// --- Moisture thresholds ---
// FC-28: 0 = very wet, 1023 = very dry
const int THRESHOLD_DRY = 700;  // Above: dry soil

void setup() {
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_RELAY, OUTPUT);
  digitalWrite(PIN_RELAY, HIGH); // Pump off at startup
  Serial.begin(9600);
  Serial.println("=== Smart Irrigation System Started ===");
}

void loop() {
  int reading  = analogRead(PIN_SENSOR);
  int moisture = map(reading, 1023, 0, 0, 100);

  Serial.print("Reading: ");
  Serial.print(reading);
  Serial.print(" | Moisture: ");
  Serial.print(moisture);
  Serial.print("% -> ");

  if (reading > THRESHOLD_DRY) {
    // DRY -> pump ON + green LED off
    digitalWrite(PIN_GREEN, LOW);
    digitalWrite(PIN_RELAY, LOW);
    Serial.println("DRY -> Pump ON");
  } else {
    // MOIST -> pump OFF + green LED on
    digitalWrite(PIN_GREEN, HIGH);
    digitalWrite(PIN_RELAY, HIGH);
    Serial.println("MOIST -> Pump OFF");
  }
  delay(1000); // Wait 1 second between readings
}
```

---

## Instrucciones de uso

1. **Conecta** todos los componentes según el diagrama de conexiones
2. **Abre** el Arduino IDE en tu computador
3. **Copia** el código fuente y pégalo en un nuevo sketch
4. **Selecciona** la placa: `Herramientas → Placa → Arduino UNO`
5. **Selecciona** el puerto: `Herramientas → Puerto → COMx`
6. **Sube** el código con el botón de carga (→)
7. **Coloca** el sensor en la tierra de tu planta
8. **Sumerge** la bomba en un recipiente con agua
9. **Observa** el LED y la bomba responder automáticamente

>  Hay que asegurarse de que la bomba esté sumergida en agua antes de encender el sistema.

---

## Resultados

| Lectura cruda | Humedad (%) | Estado bomba |
|---|---|---|
| 619 | 39% | OFF |
| 657 | 35% | OFF |
| 664 | 35% | OFF |
| 772 | 24% | ON |
| 931 | 8%  | ON |
| 999 | 2%  | ON |

---

## Autores

- Valentina López Hernández
- Isabella Montenegro Morales
- Lina Guarín Chitiva
- Ivonne Bernal Castillo

**Universidad de San Buenaventura — Ingeniería Multimedia**
Bogotá, Colombia

---

## 📚 Referencias

- [Arduino UNO Rev3 Datasheet](https://docs.arduino.cc/hardware/uno-rev3)
- [FC-28 Soil Moisture Sensor Datasheet](https://handsontec.com/dataspecs/module/soil%20moisture%20sensor.pdf)
- [SRD-05VDC-SL-C Relay Module Datasheet](https://songle.com)
- [FAO — Water loss in irrigation systems](https://www.wearewater.org/es/insights/desperdicio-hidrico-acabar-con-las-perdidas-de-agua-prioridad-mundial/)
