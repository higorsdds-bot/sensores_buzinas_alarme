int celsius = 0;
int sensor = 0;
int buzina = 12;
int som = 13;

void setup() { 
  pinMode(A0, INPUT);
  Serial.begin(9600);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(buzina, OUTPUT);
  pinMode(som, OUTPUT);
  Serial.println(" Iniciando sistema.. ");
  delay(2100);
}

void loop() {
  
  // 1. Lê o valor bruto do sensor (0 a 1023)
  sensor = analogRead(A0);

  // 2. Converte o valor lido para Voltagem (em milivolts)
  float voltagem = sensor * (5000.0 / 1023.0);

  // 3. Converte a voltagem para Graus Celsius
  celsius = (voltagem - 500) / 10;
  
  Serial.print(" Medidor do sensor: ");
  Serial.println(sensor);
  Serial.print(" Temperatura: ");
  //// 
  Serial.println(String(celsius) + (char)176 + "C"); 
  // exibir corrigido com chatIA pois estava sendo exibiddo " Temperatura: 24ÂºC"
  delay(1000);

  // LED VERDE 
  if (celsius >= 1 && celsius <= 24) { 
    digitalWrite(9, LOW);    
    digitalWrite(10, HIGH); 
    digitalWrite(7, LOW);    
    noTone(buzina);          // Buzina vermelha OFF
    noTone(som);             // Buzina azul OFF
  }
  
  // LED VERMELHO 
  if (celsius >= 29 && celsius <= 125) { 
    digitalWrite(9, HIGH);  
    digitalWrite(10, LOW);   
    digitalWrite(7, LOW);    
    tone(buzina, 200);       // Buzina vermelha ON
    noTone(som);             // Buzina azul OFF 
  }
  
  // LED AZUL 
  if (celsius <= 0) {
    digitalWrite(9, LOW);    
    digitalWrite(10, LOW);   
    digitalWrite(7, HIGH);   
    noTone(buzina);          // Buzina vermelha OFF  
    tone(som, 150);          // Buzina azul ON
  }
 
  delay(1000);
}