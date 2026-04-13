#include <LiquidCrystal.h>

// Inicializa o display LCD com os pinos utilizados
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Definição dos pinos de entrada e saída
int ldrPin = A0;        // Pino do sensor LDR (luminosidade)
int ledVerde = 8;       // LED indicador de baixa luminosidade
int ledAmarelo = 9;     // LED indicador de luminosidade média
int ledVermelho = 10;   // LED indicador de alta luminosidade
int buzzer = 7;         // Buzzer para alerta sonoro

// Variáveis de controle de tempo e estado do buzzer
unsigned long tempoAnterior = 0;
bool buzzerEstado = false;

// =======================
// Definição do caractere personalizado (Alien)
// =======================
byte alien[8] = {
  B00100,
  B01110,
  B11111,
  B10101,
  B11111,
  B01110,
  B01010,
  B10001
};

// Variáveis para controle da animação
int posAlien = 10;                 // Posição inicial do alien no LCD
int direcao = 1;                  // Direção do movimento (1 = direita, -1 = esquerda)
unsigned long tempoAnimacao = 0;  // Controle de tempo da animação
const int intervaloAnimacao = 300; // Intervalo entre movimentos (ms)

// =======================
// Função de configuração inicial
// =======================
void setup() {
  // Configura os pinos como saída
  pinMode(ledVerde, OUTPUT);
  pinMode(ledAmarelo, OUTPUT);
  pinMode(ledVermelho, OUTPUT);
  pinMode(buzzer, OUTPUT);

  // Inicializa o display LCD (16 colunas x 2 linhas)
  lcd.begin(16, 2);

  // Registra o caractere personalizado na posição 0
  lcd.createChar(0, alien);

  // Exibe mensagem inicial
  lcd.setCursor(0, 0);
  lcd.print("Bem-vindo!");
  delay(2000);
  lcd.clear();
}

// =======================
// Loop principal
// =======================
void loop() {
  // Leitura do valor analógico do LDR (0 a 1023)
  int valorLDR = analogRead(ldrPin);

  // Conversão para porcentagem de luminosidade (0% a 100%)
  int luminosidade = map(valorLDR, 0, 1023, 0, 100);

  // Exibe título na primeira linha do LCD
  lcd.setCursor(0, 0);
  lcd.print("Luminosidade:");

  // Exibe o valor da luminosidade na segunda linha
  lcd.setCursor(0, 1);
  lcd.print(luminosidade);
  lcd.print("%      "); // Espaços para limpar caracteres anteriores

  // Desliga todos os LEDs antes de aplicar a lógica
  digitalWrite(ledVerde, LOW);
  digitalWrite(ledAmarelo, LOW);
  digitalWrite(ledVermelho, LOW);

  // =======================
  // Controle de LEDs e Buzzer baseado na luminosidade
  // =======================

  // 🔵 Baixa luminosidade (0% - 30%)
  if (luminosidade <= 30) {
    digitalWrite(ledVerde, HIGH);
    digitalWrite(buzzer, LOW); // Sem som
  }

  // 🟡 Média luminosidade (31% - 60%)
  else if (luminosidade <= 60) {
    digitalWrite(ledAmarelo, HIGH);

    unsigned long tempoAtual = millis();

    // Alterna o estado do buzzer a cada 3 segundos
    if (tempoAtual - tempoAnterior >= 3000) {
      tempoAnterior = tempoAtual;
      buzzerEstado = !buzzerEstado;
      digitalWrite(buzzer, buzzerEstado);
    }
  }

  // 🔴 Alta luminosidade (acima de 60%)
  else {
    digitalWrite(ledVermelho, HIGH);
    digitalWrite(buzzer, LOW); // Sem som
  }

  // =======================
  // Animação do Alien no LCD
  // =======================
  if (millis() - tempoAnimacao > intervaloAnimacao) {
    tempoAnimacao = millis();

    // Apaga a posição anterior do alien
    lcd.setCursor(posAlien, 1);
    lcd.print(" ");

    // Atualiza a posição com base na direção
    posAlien += direcao;

    // Limita o movimento do alien para não sobrescrever o valor da luminosidade
    if (posAlien >= 15) direcao = -1;
    if (posAlien <= 8) direcao = 1;
  }

  // Desenha o alien na nova posição
  lcd.setCursor(posAlien, 1);
  lcd.write(byte(0));

  // Pequeno delay para estabilidade do sistema
  delay(150);
}