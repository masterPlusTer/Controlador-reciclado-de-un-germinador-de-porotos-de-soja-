#include <Arduino.h>

#define DIO 2
#define CLK 3
#define STB 4

uint8_t memoria[14] = {0};

int numero = 0;

uint8_t brillo = 3;

// ========================================
// TABLA PERSONALIZADA DE NUMEROS
// ========================================

const uint8_t digitos[10] = {

  0x7E, // 0
  0x0A, // 1
  0x6D, // 2
  0x2F, // 3
  0x1B, // 4
  0x37, // 5
  0x77, // 6
  0x2A, // 7
  0x7F, // 8
  0x3F  // 9
};

// ========================================
// DIRECCIONES DE LOS DIGITOS
// ========================================

#define CENTENAS 4
#define DECENAS  2
#define UNIDADES 0
#define LEDS     6

// ========================================
// MAPA DE LEDS
// ========================================

#define LED1 0x10
#define LED2 0x20
#define LED3 0x04
#define LED4 0x40

// ========================================
// ENVIAR BYTE
// ========================================

void enviarByte(uint8_t valor) {

  for (uint8_t i = 0; i < 8; i++) {

    digitalWrite(CLK, LOW);

    digitalWrite(DIO, valor & 1);

    delayMicroseconds(5);

    digitalWrite(CLK, HIGH);

    delayMicroseconds(5);

    valor >>= 1;
  }
}

// ========================================
// LEER BYTE
// ========================================

uint8_t leerByte() {

  uint8_t valor = 0;

  for (uint8_t i = 0; i < 8; i++) {

    digitalWrite(CLK, LOW);

    delayMicroseconds(5);

    if (digitalRead(DIO)) {

      valor |= (1U << i);
    }

    digitalWrite(CLK, HIGH);

    delayMicroseconds(5);
  }

  return valor;
}

// ========================================
// TERMINAR COMUNICACION
// ========================================

void terminar() {

  digitalWrite(STB, HIGH);

  delayMicroseconds(5);
}

// ========================================
// ENVIAR COMANDO
// ========================================

void comando(uint8_t valor) {

  digitalWrite(STB, LOW);

  enviarByte(valor);

  terminar();
}

// ========================================
// ACTUALIZAR DISPLAY
// ========================================

void actualizar() {

  comando(0x40);

  digitalWrite(STB, LOW);

  enviarByte(0xC0);

  for (uint8_t i = 0; i < 14; i++) {

    enviarByte(memoria[i]);
  }

  terminar();
}

// ========================================
// CONTROL DE BRILLO
// ========================================

void ajustarBrillo(uint8_t nivel) {

  brillo = nivel & 0x07;

  comando(0x88 | brillo);
}

// ========================================
// APAGAR TODO
// ========================================

void apagarTodo() {

  memset(memoria, 0, sizeof(memoria));

  actualizar();
}

// ========================================
// ENCENDER TODO
// ========================================

void encenderTodo() {

  memset(memoria, 0xFF, sizeof(memoria));

  actualizar();
}

// ========================================
// MOSTRAR NUMERO DE 000 A 999
// ========================================

void mostrarNumero(int valor) {

  valor = constrain(valor, 0, 999);

  int centenas = valor / 100;

  int decenas = (valor / 10) % 10;

  int unidades = valor % 10;

  memoria[CENTENAS] = digitos[centenas];

  memoria[DECENAS] = digitos[decenas];

  memoria[UNIDADES] = digitos[unidades];

  actualizar();
}

// ========================================
// ENCENDER LED INDIVIDUAL
// ========================================

void encenderLed(uint8_t led) {

  switch (led) {

    case 1:
      memoria[LEDS] |= LED1;
      break;

    case 2:
      memoria[LEDS] |= LED2;
      break;

    case 3:
      memoria[LEDS] |= LED3;
      break;

    case 4:
      memoria[LEDS] |= LED4;
      break;
  }

  actualizar();
}

// ========================================
// APAGAR LED INDIVIDUAL
// ========================================

void apagarLed(uint8_t led) {

  switch (led) {

    case 1:
      memoria[LEDS] &= ~LED1;
      break;

    case 2:
      memoria[LEDS] &= ~LED2;
      break;

    case 3:
      memoria[LEDS] &= ~LED3;
      break;

    case 4:
      memoria[LEDS] &= ~LED4;
      break;
  }

  actualizar();
}

// ========================================
// APAGAR TODOS LOS LEDS
// ========================================

void apagarLeds() {

  memoria[LEDS] = 0;

  actualizar();
}

// ========================================
// LEER BOTONES
// ========================================

uint8_t leerBotones() {

  uint8_t teclas[5];

  uint8_t actual = 0;

  digitalWrite(STB, LOW);

  enviarByte(0x42);

  pinMode(DIO, INPUT_PULLUP);

  delayMicroseconds(10);

  for (uint8_t i = 0; i < 5; i++) {

    teclas[i] = leerByte();
  }

  terminar();

  pinMode(DIO, OUTPUT);

  if (teclas[2] & 0x01) actual |= 1; // K1
  if (teclas[2] & 0x08) actual |= 2; // K2
  if (teclas[1] & 0x01) actual |= 4; // K3
  if (teclas[3] & 0x01) actual |= 8; // K4

  return actual;
}

// ========================================
// ACCIONES DE LOS BOTONES
// ========================================

void procesarBotones() {

  static uint8_t ultimaLectura = 0;

  static uint8_t estadoEstable = 0;

  static unsigned long ultimoCambio = 0;

  uint8_t lectura = leerBotones();

  if (lectura != ultimaLectura) {

    ultimaLectura = lectura;

    ultimoCambio = millis();
  }

  if (millis() - ultimoCambio < 40) {
    return;
  }

  if (lectura == estadoEstable) {
    return;
  }

  uint8_t pulsados = lectura & ~estadoEstable;

  estadoEstable = lectura;

  // Actualizar los LED segun los botones

  memoria[LEDS] = 0;

  if (lectura & 1) memoria[LEDS] |= LED1;
  if (lectura & 2) memoria[LEDS] |= LED2;
  if (lectura & 4) memoria[LEDS] |= LED3;
  if (lectura & 8) memoria[LEDS] |= LED4;

  // K1 - AUMENTAR

  if (pulsados & 1) {

    numero++;

    if (numero > 999) {
      numero = 0;
    }

    Serial.print("K1 - Numero: ");
    Serial.println(numero);
  }

  // K2 - DISMINUIR

  if (pulsados & 2) {

    numero--;

    if (numero < 0) {
      numero = 999;
    }

    Serial.print("K2 - Numero: ");
    Serial.println(numero);
  }

  // K3 - REINICIAR

  if (pulsados & 4) {

    numero = 0;

    Serial.println("K3 - Reiniciado");
  }

  // K4 - CAMBIAR BRILLO

  if (pulsados & 8) {

    ajustarBrillo((brillo + 1) % 8);

    Serial.print("K4 - Brillo: ");
    Serial.println(brillo);
  }

  mostrarNumero(numero);
}

// ========================================
// DEMOSTRACION INICIAL
// ========================================

void demostracion() {

  Serial.println("Prueba general");

  encenderTodo();

  delay(2000);

  apagarTodo();

  delay(500);

  // Mostrar 000, 111, 222... 999

  for (int i = 0; i <= 9; i++) {

    mostrarNumero(i * 111);

    delay(700);
  }

  // Comprobar orden de digitos

  mostrarNumero(123);

  Serial.println("Debe mostrar 123");

  delay(2000);

  // Comprobar los cuatro LED

  for (int i = 1; i <= 4; i++) {

    Serial.print("LED: ");
    Serial.println(i);

    encenderLed(i);

    delay(700);

    apagarLed(i);

    delay(150);
  }

  numero = 0;

  mostrarNumero(numero);
}

// ========================================
// CONFIGURACION INICIAL
// ========================================

void setup() {

  Serial.begin(115200);

  digitalWrite(STB, HIGH);
  digitalWrite(CLK, HIGH);
  digitalWrite(DIO, HIGH);

  pinMode(STB, OUTPUT);
  pinMode(CLK, OUTPUT);
  pinMode(DIO, OUTPUT);

  delay(200);

  comando(0x03);

  comando(0x80);

  apagarTodo();

  ajustarBrillo(3);

  Serial.println("=========================");
  Serial.println(" TM1628A CONTROLADOR V1");
  Serial.println("=========================");

  demostracion();

  Serial.println("Sistema listo");
}

// ========================================
// BUCLE PRINCIPAL
// ========================================

void loop() {

  procesarBotones();

  delay(5);
}
