#include <LiquidCrystal.h>
#include <Servo.h>

LiquidCrystal lcd(12,11,10,9,8,7);
Servo painel;

// Sensores
const int sensorTemp = A0;
const int sensorLuz = A1;

// LEDs
const int ledVerde = 2;
const int ledAmarelo = 3;
const int ledVermelho = 4;

// Atuadores
const int buzzer = 5;
const int servoPin = 6;

// Controle de tempo
unsigned long ultimoMonitoramento = 0;
unsigned long ultimoLCD = 0;
unsigned long ultimoRelatorio = 0;

// Variáveis
float temperaturaBateria = 0;
int intensidadeLuz = 0;

void setup()
{
    Serial.begin(9600);

    pinMode(ledVerde, OUTPUT);
    pinMode(ledAmarelo, OUTPUT);
    pinMode(ledVermelho, OUTPUT);
    pinMode(buzzer, OUTPUT);

    painel.attach(servoPin);

    lcd.begin(16,2);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("MISSAO ESP-01");

    lcd.setCursor(0,1);
    lcd.print("Carlos A Neto");

    delay(2500);
    lcd.clear();
}

void lerSensores()
{
    int leituraTemp = analogRead(sensorTemp);
    int leituraLuz = analogRead(sensorLuz);

    temperaturaBateria =
        ((float)leituraTemp * 100.0) / 1023.0;

    intensidadeLuz = leituraLuz;
}

void controlarTemperatura()
{
    if(temperaturaBateria < 40)
    {
        digitalWrite(ledVerde,HIGH);
        digitalWrite(ledAmarelo,LOW);
        digitalWrite(ledVermelho,LOW);

        noTone(buzzer);
    }
    else if(temperaturaBateria < 55)
    {
        digitalWrite(ledVerde,LOW);
        digitalWrite(ledAmarelo,HIGH);
        digitalWrite(ledVermelho,LOW);

        tone(buzzer,1200);
    }
    else
    {
        digitalWrite(ledVerde,LOW);
        digitalWrite(ledAmarelo,LOW);
        digitalWrite(ledVermelho,HIGH);

        tone(buzzer,2500);
    }
}

void ajustarPainel()
{
    if(intensidadeLuz < 300)
    {
        painel.write(180);
    }
    else if(intensidadeLuz < 700)
    {
        painel.write(90);
    }
    else
    {
        painel.write(0);
    }
}

void atualizarLCD()
{
    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("Temp:");
    lcd.print(temperaturaBateria,1);
    lcd.print("C");

    lcd.setCursor(0,1);

    if(temperaturaBateria < 40)
    {
        lcd.print("OPERACIONAL");
    }
    else if(temperaturaBateria < 55)
    {
        lcd.print("EM ALERTA");
    }
    else
    {
        lcd.print("CRITICO");
    }
}

void enviarTelemetria()
{
    Serial.println("==============");

    Serial.print("Temperatura: ");
    Serial.print(temperaturaBateria);
    Serial.println(" C");

    Serial.print("Luminosidade: ");
    Serial.println(intensidadeLuz);

    if(temperaturaBateria < 40)
    {
        Serial.println("Modo Operacional");
    }
    else if(temperaturaBateria < 55)
    {
        Serial.println("Modo de Alerta");
    }
    else
    {
        Serial.println("Emergencia Termica");
    }

    Serial.println("==============");
}

void loop()
{
    unsigned long agora = millis();

    if(agora - ultimoMonitoramento >= 200)
    {
        ultimoMonitoramento = agora;

        lerSensores();
        controlarTemperatura();
        ajustarPainel();
    }

    if(agora - ultimoLCD >= 1000)
    {
        ultimoLCD = agora;

        atualizarLCD();
    }

    if(agora - ultimoRelatorio >= 3000)
    {
        ultimoRelatorio = agora;

        enviarTelemetria();
    }
}