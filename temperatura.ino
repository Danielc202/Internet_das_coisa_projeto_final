// O codigo do projeto também está aqui
// Porem é atualizado para funcionar no tikercard ou projetos reais 
// Obrigado por chegar até aqui
// Link do projeto https://www.tinkercad.com/things/23ZOxwxIibt-inicioprojetofim?sharecode=ibwetK3IJ3UVWN3owEi2tV-c7C0USr6v7m8D490QBww

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>


LiquidCrystal_I2C lcd(0x26, 16, 2);


Servo servoDirecionador;


const int PIN_SENSOR_ESQ = A0;
const int PIN_SENSOR_DIR = A1;

const int PIN_SERVO = 9;
const int PIN_MOTOR = 7;


const float TEMP_LIGA = 30.0;
const float TEMP_DESLIGA = 28.0;

bool motorLigado = false;

void setup()
{
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  servoDirecionador.attach(PIN_SERVO);

  pinMode(PIN_MOTOR, OUTPUT);
  digitalWrite(PIN_MOTOR, LOW);

  lcd.setCursor(0, 0);
  lcd.print("Sistema Pronto");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando...");

  delay(2000);
}

void loop()
{

  int leituraEsq = analogRead(PIN_SENSOR_ESQ);
  int leituraDir = analogRead(PIN_SENSOR_DIR);

  float tensaoEsq = leituraEsq * (5.0 / 1023.0);
  float tensaoDir = leituraDir * (5.0 / 1023.0);

  float tempEsq = (tensaoEsq - 0.5) * 100.0;
  float tempDir = (tensaoDir - 0.5) * 100.0;

 
  Serial.print("Esq: ");
  Serial.print(tempEsq);
  Serial.print(" C  |  Dir: ");
  Serial.print(tempDir);
  Serial.println(" C");


  float tempMaior = max(tempEsq, tempDir);


  if (tempMaior >= TEMP_LIGA)
  {
    motorLigado = true;
  }
  else if (tempMaior <= TEMP_DESLIGA)
  {
    motorLigado = false;
  }

  digitalWrite(PIN_MOTOR, motorLigado);


  if (tempEsq > tempDir)
  {
    servoDirecionador.write(0);
  }
  else if (tempDir > tempEsq)
  {
    servoDirecionador.write(180);
  }
  else
  {
    servoDirecionador.write(90);
  }

 
  lcd.setCursor(0, 0);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print("                ");

  if (tempEsq > tempDir)
  {
    lcd.setCursor(0, 0);
    lcd.print("ESQ ");
    lcd.print(tempEsq, 1);
    lcd.print((char)223);
    lcd.print("C");
  }
  else
  {
    lcd.setCursor(0, 0);
    lcd.print("DIR ");
    lcd.print(tempDir, 1);
    lcd.print((char)223);
    lcd.print("C");
  }

  lcd.setCursor(0, 1);

  if (motorLigado)
    lcd.print("Motor: ON ");
  else
    lcd.print("Motor: OFF");

  delay(1000);
}