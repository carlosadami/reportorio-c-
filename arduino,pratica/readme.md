// ======================================================
// PROJETO: SISTEMA AUTÔNOMO DE MONITORAMENTO ESPACIAL
// Autor: Carlos Alberto Adami Da Silva Neto
// Objetivo:
// Monitorar temperatura e luminosidade de um sistema
// aeroespacial, realizando ações automáticas para
// garantir segurança e eficiência operacional.
// ======================================================


// Bibliotecas utilizadas para controle do LCD e Servo
#include <LiquidCrystal.h>
#include <Servo.h>


// ======================================================
// CONFIGURAÇÃO DO DISPLAY LCD
// ======================================================
// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12,11,10,9,8,7);


// ======================================================
// CONFIGURAÇÃO DO SERVO MOTOR
// ======================================================
// Responsável pelo reposicionamento automático do
// painel solar conforme a incidência de luz.
Servo painel;


// ======================================================
// CONFIGURAÇÃO DOS SENSORES
// ======================================================

// Potenciômetro simulando temperatura da bateria
const int sensorTemp = A0;

// LDR simulando incidência de luz solar
const int sensorLuz = A1;


// ======================================================
// LEDs DE STATUS DO SISTEMA
// ======================================================

// Sistema operando normalmente
const int ledVerde = 2;

// Sistema em atenção
const int ledAmarelo = 3;

// Situação crítica
const int ledVermelho = 4;


// ======================================================
// ATUADORES
// ======================================================

// Alarme sonoro
const int buzzer = 5;

// Pino do servo motor
const int servoPin = 6;


// ======================================================
// CONTROLE DE TEMPORIZAÇÃO
// ======================================================
// Variáveis utilizadas para evitar uso excessivo
// de delay() e manter o sistema responsivo.

unsigned long ultimoMonitoramento = 0;
unsigned long ultimoLCD = 0;
unsigned long ultimoRelatorio = 0;


// ======================================================
// VARIÁVEIS DE MONITORAMENTO
// ======================================================

// Armazena a temperatura simulada
float temperaturaBateria = 0;

// Armazena o valor lido pelo LDR
int intensidadeLuz = 0;

 Sistema Autônomo de Monitoramento Aeroespacial

## Autor

Carlos Alberto Adami Da Silva Neto

---

 1. Introdução

Este projeto foi desenvolvido com o objetivo de simular um sistema embarcado utilizado em missões aeroespaciais. Em ambientes espaciais, diversos equipamentos precisam operar de forma autônoma, realizando monitoramento constante das condições do sistema e tomando decisões automaticamente para evitar falhas.

O sistema proposto monitora a temperatura de uma bateria e a incidência de luz solar. A partir dessas informações, o Arduino executa ações automáticas para proteger o equipamento e otimizar seu funcionamento.

---

 2. Objetivo do Projeto

Desenvolver um sistema inteligente capaz de:

- Monitorar temperatura.
- Monitorar luminosidade.
- Exibir informações em um display LCD.
- Acionar alarmes visuais.
- Acionar alarmes sonoros.
- Posicionar automaticamente um painel solar.
- Gerar telemetria para análise do sistema.

---

 3. Problema Proposto

Equipamentos aeroespaciais trabalham em ambientes extremos, onde não existe intervenção humana imediata.

Uma elevação excessiva de temperatura pode causar:

- Perda de desempenho.
- Danos aos componentes eletrônicos.
- Falhas de comunicação.
- Redução da vida útil das baterias.

Além disso, a baixa incidência de luz solar reduz a capacidade de geração de energia dos painéis solares.

Dessa forma, torna-se necessário um sistema capaz de monitorar continuamente essas variáveis e reagir automaticamente.

---

 4. Solução Desenvolvida

Foi desenvolvido um sistema embarcado utilizando Arduino Uno que realiza monitoramento contínuo de temperatura e luminosidade.

O sistema é capaz de:

- Detectar alterações na temperatura.
- Classificar o estado operacional.
- Emitir alertas visuais.
- Emitir alertas sonoros.
- Ajustar automaticamente o painel solar.
- Informar dados em tempo real através de LCD.
- Registrar informações no Monitor Serial.

---

 5. Componentes Utilizados

 Arduino Uno

Responsável pelo processamento de todas as informações do sistema.



- Leitura dos sensores.
- Processamento dos dados.
- Controle dos atuadores.
- Comunicação serial.

---

 Potenciômetro

Utilizado para simular o sensor de temperatura.

Função:

Permitir a variação manual da temperatura para testes e simulações.



