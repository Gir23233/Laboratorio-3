//*****************************************
// Universidad del Valle de Guatemala
// Electrónica Digital 2
// Christian Girón
// 27/08/2026
// Laboratorio 3 - UART
// MCU: ESP32 Dev Kit V1
//*****************************************

#include <Arduino.h>
#include <LiquidCrystal.h>


// =====================================================
// DEFINICIÓN DE PINES
// =====================================================

// Potenciómetros
#define POT_ROJO 35
#define POT_VERDE 34


// =====================================================
// LED RGB
// =====================================================

#define LED_ROJO 15
#define LED_VERDE 5
#define LED_AZUL 4


// =====================================================
// LCD EN MODO DE 8 BITS
// =====================================================

// RS, E, D0, D1, D2, D3, D4, D5, D6, D7

LiquidCrystal lcd(
    13, 12,
    32, 33, 21, 19,
    14, 27, 26, 25
);


// =====================================================
// VARIABLES
// =====================================================

int lecturaRojo = 0;
int lecturaVerde = 0;

int valorRojo = 0;
int valorVerde = 0;

// Contador azul
int valorAzul = 0;

// Carácter recibido mediante UART
char datoRecibido;


// =====================================================
// SETUP
// =====================================================

void setup()
{
    // -------------------------------------------------
    // UART
    // -------------------------------------------------

    Serial.begin(115200);


    // -------------------------------------------------
    // POTENCIÓMETROS
    // -------------------------------------------------

    pinMode(POT_ROJO, INPUT);
    pinMode(POT_VERDE, INPUT);


    // -------------------------------------------------
    // LED RGB
    // -------------------------------------------------

    pinMode(LED_ROJO, OUTPUT);
    pinMode(LED_VERDE, OUTPUT);
    pinMode(LED_AZUL, OUTPUT);


    // -------------------------------------------------
    // APAGAR RGB AL INICIO
    // -------------------------------------------------
    //
    // 

    analogWrite(LED_ROJO, 255);
    analogWrite(LED_VERDE, 255);
    analogWrite(LED_AZUL, 255);


    // -------------------------------------------------
    // LCD
    // -------------------------------------------------

    lcd.begin(16, 2);
    lcd.clear();


    // -------------------------------------------------
    // UART
    // -------------------------------------------------

    Serial.println("Laboratorio 3 - UART");
    Serial.println("+ = aumentar azul");
    Serial.println("- = disminuir azul");
}


// =====================================================
// LOOP
// =====================================================

void loop()
{

    // =================================================
    // PARTE 1
    // LECTURA DE LOS POTENCIÓMETROS
    // =================================================

    lecturaRojo = analogRead(POT_ROJO);
    lecturaVerde = analogRead(POT_VERDE);


    // Convertir las lecturas ADC a 8 bits
    // 0 - 4095  --->  0 - 255

    valorRojo = map(lecturaRojo, 0, 4095, 0, 255);

    valorVerde = map(lecturaVerde, 0, 4095, 0, 255);


    // =================================================
    // PARTE 3
    // UART
    // =================================================

    while (Serial.available() > 0)
    {
        datoRecibido = Serial.read();


        //+ aumenta azul

        if (datoRecibido == '+')
        {
            if (valorAzul < 255)
            {
                valorAzul++;
            }
        }


        //- disminuye azul

        else if (datoRecibido == '-')
        {
            if (valorAzul > 0)
            {
                valorAzul--;
            }
        }
    }


    // =================================================
    // PARTE 4
    // PWM DEL LED RGB
    // =================================================
    //
    // RGB ánodo común:
    //
    //

    analogWrite(LED_ROJO, 255 - valorRojo);

    analogWrite(LED_VERDE, 255 - valorVerde);

    analogWrite(LED_AZUL, 255 - valorAzul);


    // =================================================
    // UART
    // =================================================

    Serial.print("Rojo: ");
    Serial.print(valorRojo);

    Serial.print("    Verde: ");
    Serial.print(valorVerde);

    Serial.print("    Azul: ");
    Serial.println(valorAzul);


    // =================================================
    // PARTE 2
    // LCD
    // =================================================


    lcd.setCursor(0, 0);
    lcd.print("                ");

    lcd.setCursor(0, 0);
    lcd.print("Rojo:");
    lcd.print(valorRojo);


    // -------------------------------------------------
    // FILA 2
    // -------------------------------------------------
    

    lcd.setCursor(0, 1);
    lcd.print("                ");

    lcd.setCursor(0, 1);

    lcd.print("V:");
    lcd.print(valorVerde);

    lcd.print(" Azul:");
    lcd.print(valorAzul);


    // =================================================
    // RETARDO
    // =================================================

    delay(100);
}