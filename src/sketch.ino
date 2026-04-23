// =====================================================================
// FarmTech Solutions - Fase 2 | Um Mapa do Tesouro
// Sistema de Irrigação Inteligente para Pomar de Abacate
// Autor: Caio Felix Carrijo - RM 570459
// =====================================================================
// Cultura alvo: ABACATE (Persea americana)
// Variedades da fazenda (Uberlândia/MG): Fortuna, Margarida, Breda,
// Quintal e Geada.
//
// Por que abacate é sensível?
//   - Raízes superficiais e MUITO vulneráveis ao encharcamento
//     (apodrecimento = morte da árvore em semanas).
//   - Precisa de solo levemente ácido: pH entre 5,5 e 6,5.
//   - Requer N-P-K equilibrado ao longo do ano.
//
// Componentes mapeados:
//   DHT22         -> Umidade do solo (%)     [simulado pela umidade do ar]
//   Potenciômetro -> Nível de pH do solo     [mapeado 0-14]
//   Chave N       -> Presença de Nitrogênio  (ligada = presente)
//   Chave P       -> Presença de Fósforo     (ligada = presente)
//   Chave K       -> Presença de Potássio    (ligada = presente)
//   Relé          -> Bomba de irrigação      (LIGA / DESLIGA)
//   LED           -> Indicador visual da bomba
// =====================================================================

#include <DHT.h>

// ---------------- Definição dos pinos ----------------
#define PINO_DHT     15
#define TIPO_DHT     DHT22
#define PINO_LDR     34   // entrada analógica (ADC1) - potenciômetro simulando pH
#define PINO_BTN_N   12
#define PINO_BTN_P   13
#define PINO_BTN_K   14
#define PINO_RELE    26
#define PINO_LED     27

// ---------------- Limites agronômicos para o abacate ----------------
const float UMIDADE_MINIMA = 50.0;   // abaixo disso = solo seco, precisa água
const float UMIDADE_MAXIMA = 75.0;   // acima disso = risco de apodrecer raiz
const float PH_MINIMO      = 5.5;    // limite inferior ideal
const float PH_MAXIMO      = 6.5;    // limite superior ideal

DHT dht(PINO_DHT, TIPO_DHT);

// =====================================================================
void setup() {
  Serial.begin(115200);

  // Chaves usam pull-up interno: ligada = LOW, desligada = HIGH
  pinMode(PINO_BTN_N, INPUT_PULLUP);
  pinMode(PINO_BTN_P, INPUT_PULLUP);
  pinMode(PINO_BTN_K, INPUT_PULLUP);

  pinMode(PINO_RELE, OUTPUT);
  pinMode(PINO_LED,  OUTPUT);
  digitalWrite(PINO_RELE, LOW);
  digitalWrite(PINO_LED,  LOW);

  dht.begin();

  Serial.println("======================================================");
  Serial.println("  FarmTech - Irrigacao Inteligente | Pomar de Abacate");
  Serial.println("  Caio Felix Carrijo - RM 570459");
  Serial.println("======================================================");
  delay(2000);
}

// =====================================================================
void loop() {
  // ---- 1. Leitura dos sensores ----
  float umidade = dht.readHumidity();
  float temperatura = dht.readTemperature();

  int leituraLDR = analogRead(PINO_LDR);          // 0 a 4095 no ESP32
  float pH = map(leituraLDR, 0, 4095, 0, 140) / 10.0;  // converte pra 0.0-14.0

  // Chaves: LOW = ligada = nutriente PRESENTE
  bool temN = (digitalRead(PINO_BTN_N) == LOW);
  bool temP = (digitalRead(PINO_BTN_P) == LOW);
  bool temK = (digitalRead(PINO_BTN_K) == LOW);

  // ---- 2. Lógica de decisão agronômica ----
  bool nutrientesOk = temN && temP && temK;
  bool phOk         = (pH >= PH_MINIMO && pH <= PH_MAXIMO);
  bool soloSeco     = (umidade < UMIDADE_MINIMA);
  bool soloEncharcado = (umidade > UMIDADE_MAXIMA);

  bool ligarBomba = false;
  String motivo = "";

  if (soloEncharcado) {
    // REGRA DE OURO do abacate: nunca irrigar solo encharcado
    motivo = "BLOQUEADO - Solo encharcado (risco de apodrecer a raiz)";
  } else if (!phOk) {
    motivo = "BLOQUEADO - pH fora da faixa ideal (5.5 - 6.5)";
  } else if (!nutrientesOk) {
    motivo = "BLOQUEADO - Faltam nutrientes (N, P ou K ausentes)";
  } else if (soloSeco) {
    ligarBomba = true;
    motivo = "LIGADA - Solo seco, pH ok e nutrientes completos";
  } else {
    motivo = "DESLIGADA - Umidade adequada, nao precisa irrigar agora";
  }

  // ---- 3. Aciona o relé e o LED ----
  digitalWrite(PINO_RELE, ligarBomba ? HIGH : LOW);
  digitalWrite(PINO_LED,  ligarBomba ? HIGH : LOW);

  // ---- 4. Relatório no Serial Monitor ----
  Serial.println("------------------------------------------------------");
  Serial.print("Umidade do solo : "); Serial.print(umidade, 1);    Serial.println(" %");
  Serial.print("Temperatura     : "); Serial.print(temperatura, 1); Serial.println(" C");
  Serial.print("pH do solo      : "); Serial.println(pH, 2);
  Serial.print("Nitrogenio (N)  : "); Serial.println(temN ? "presente" : "AUSENTE");
  Serial.print("Fosforo    (P)  : "); Serial.println(temP ? "presente" : "AUSENTE");
  Serial.print("Potassio   (K)  : "); Serial.println(temK ? "presente" : "AUSENTE");
  Serial.print(">> Bomba        : "); Serial.println(motivo);

  delay(2500);
}
