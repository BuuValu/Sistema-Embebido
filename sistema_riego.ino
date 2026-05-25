// =============================================
// SISTEMA DE RIEGO INTELIGENTE AUTOMATIZADO
// Universidad de San Buenaventura
// Ingeniería Multimedia — Circuitos Digitales
//
// Autores:
//   - Valentina López Hernández
//   - Isabella Montenegro Morales
//   - Lina Guarín Chitiva
//   - Ivonne Bernal Castillo
//
// Descripción:
//   Sistema embebido que mide la humedad del suelo
//   mediante el sensor FC-28 y activa una bomba de
//   agua automáticamente cuando el suelo está seco.
// =============================================

// --- Definición de pines ---
const int PIN_SENSOR = A0;  // Sensor FC-28 (salida analógica)
const int PIN_GREEN  = 4;   // LED verde → suelo húmedo
const int PIN_RELAY  = 12;  // Relé → controla la bomba de agua

// --- Umbral de humedad ---
// El sensor FC-28 entrega valores entre 0 y 1023:
// 0    = suelo muy húmedo
// 1023 = suelo muy seco
// Se activa la bomba cuando la lectura supera 700 (31.6% de humedad)
const int THRESHOLD_DRY = 700;

void setup() {
  // Configurar pines como salida
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_RELAY, OUTPUT);

  // Apagar la bomba al iniciar (relé activo en LOW)
  digitalWrite(PIN_RELAY, HIGH);

  // Iniciar comunicación serial para monitoreo
  Serial.begin(9600);
  Serial.println("=== Smart Irrigation System Started ===");
}

void loop() {
  // Leer el valor analógico del sensor (0-1023)
  int reading = analogRead(PIN_SENSOR);

  // Convertir la lectura cruda a porcentaje de humedad
  // map() invierte la escala: 1023 → 0%, 0 → 100%
  int moisture = map(reading, 1023, 0, 0, 100);

  // Imprimir valores en el monitor serial
  Serial.print("Reading: ");
  Serial.print(reading);
  Serial.print(" | Moisture: ");
  Serial.print(moisture);
  Serial.print("% -> ");

  if (reading > THRESHOLD_DRY) {
    // SUELO SECO → activar bomba + apagar LED
    digitalWrite(PIN_GREEN, LOW);   // LED apagado
    digitalWrite(PIN_RELAY, LOW);   // Relé activo = bomba ON
    Serial.println("DRY -> Pump ON");

  } else {
    // SUELO HÚMEDO → apagar bomba + encender LED
    digitalWrite(PIN_GREEN, HIGH);  // LED encendido
    digitalWrite(PIN_RELAY, HIGH);  // Relé inactivo = bomba OFF
    Serial.println("MOIST -> Pump OFF");
  }

  // Esperar 1 segundo entre lecturas
  delay(1000);
}
