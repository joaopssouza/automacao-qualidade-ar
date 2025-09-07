#include <LiquidCrystal.h>

// Vetor de alocação dos pinos do display
LiquidCrystal lcd(6, 7, 5, 4, 3, 2); 

// Definições de pinos
#define sinal A0
#define digital 10
#define Led 8
#define Buzzer 30

void setup() {
  Serial.begin(9600);
  
  // Inicializa o LCD com 16 colunas e 2 linhas
  lcd.begin(16, 2); 
  lcd.setCursor(0, 0);
  lcd.print("SENSOR DE GAS:");
  
  // Configura entradas e saídas
  pinMode(sinal, INPUT);
  pinMode(digital, INPUT);
  pinMode(Led, OUTPUT);
  pinMode(Buzzer, OUTPUT);
}

void loop() {
  // Leitura do pino analógico do sensor
  int odor = analogRead(sinal);

  // Imprimindo no Serial Monitor
  Serial.print("LEITURA DA QUALIDADE DO AR: ");
  Serial.print(" ");
  Serial.println(odor);

  // Imprime o valor do sensor no display LCD na segunda linha
  lcd.setCursor(0, 1);
  lcd.print(odor);

  // Verifica se há gás no ar e configura buzzer (baseado na entrada digital)
  if (digitalRead(digital) == HIGH) {
    Serial.println("Operando normalmente!");
    digitalWrite(Led, LOW);
    digitalWrite(Buzzer, LOW);
    
    // Imprime no display LCD
    lcd.setCursor(3, 1); 
    lcd.print(" Ar limpo!");
    
  } else {
    Serial.println("Gás tóxico detectado!");
    digitalWrite(Led, HIGH);
    digitalWrite(Buzzer, HIGH);
    
    // Imprime no display LCD
    lcd.setCursor(0, 1); 
    // Corrigido de lcd.println para lcd.print, que é a função correta
    lcd.print("Ar contaminado! "); 
  }

  delay(2000);
}
