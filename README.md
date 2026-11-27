### O sistema de detecção e resfriamento automático por temperatura usando:

## Arduino Uno R3
2 sensores de temperatura TMP36 (esquerdo e direito)
1 Micro Servo
1 Motor CC com hélice (ventoinha)
1 Display LCD 16x2 com módulo I2C (endereço 0x26)

# Funcionamento
O Arduino lê a temperatura dos dois sensores TMP36.
Compara qual sensor está mais quente.
O servo gira apontando para o lado mais quente:
- Esquerda → Servo em 0°
- Direita → Servo em 180°
- Iguais → Servo em 90°
Quando a temperatura ultrapassa um valor definido, exemplo 30°C:
O motor CC ou ventoinha liga.
A hélice sopra ar para resfriar a região mais quente.
Quando a temperatura cai por exemplo, abaixo de 28°C:
O motor CC ou ventuinha desliga.
O LCD exibe:
Qual lado está mais quente.
A temperatura detectada.

## Ligações

- TMP36 Esquerdo
- VOUT → A0
- PWR → 5V
- GND → GND
- TMP36 Direito
- VOUT → A1
- PWR → 5V
- GND → GND
- Micro Servo
- Sinal → D9
- VCC → 5V
- GND → GND
- LCD I2C (0x26)
- SDA → A4
- SCL → A5
- VCC → 5V
- GND → GND

## O Motor CC ou ventoinha:

Controlado pelo pino D7 através de um transistor NPN.
Não deve ser ligado diretamente ao Arduino.

## Resumo do Código em pequenas partes

1) Leitura dos sensores

int leituraEsq = analogRead(PIN_SENSOR_ESQ);
int leituraDir = analogRead(PIN_SENSOR_DIR);

2) Leitura da temperatura

float tensaoEsq = leituraEsq * (5.0 / 1023.0);
float tempEsq = (tensaoEsq - 0.5) * 100.0;

3) controle automático do motor

if (tempMaior >= TEMP_LIGA)
{
    motorLigado = true;
}
else if (tempMaior <= TEMP_DESLIGA)
{
    motorLigado = false;
}

4) direção do (servo motor) 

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

5) Display LCD, display mostra a temperatura detectada e informa se o motor está ligado ou desligado

lcd.setCursor(0, 0);
lcd.print("ESQ ");
lcd.print(tempEsq, 1);

if (motorLigado)
    lcd.print("Motor: ON ");
else
    lcd.print("Motor: OFF");

## Objetivo Final

O sistema identifica automaticamente a região mais quente, 
direciona o fluxo de ar para ela através do servo e liga a ventoinha para resfriá-la, 
mostrando tudo no display LCD. É um projeto simples de controle térmico e 
automação que funciona muito bem em simulações no Tinkercad e em protótipos reais.
Uma coisa bem legal seria substituir o motor CC para uma ventoinha, pasta img de exemplo.

Link do projeto: https://www.tinkercad.com/things/23ZOxwxIibt-inicioprojetofim?sharecode=ibwetK3IJ3UVWN3owEi2tV-c7C0USr6v7m8D490QBww
