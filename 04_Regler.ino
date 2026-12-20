#include <OneWire.h>
#include <DallasTemperature.h>
#define ONE_WIRE_BUS 26 // Sensor an Pin 26
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
const int gatePin = 25;

const float dt = 1.0; // Zeitintervall in s
float t = 0.0; // aktuelle Zeit
float tMem = t; // vorherige Zeit

float w = 50.0; // Sollwert in °C
const float R = 100.0; // Messumfang in °C
float x = 0.0; // aktueller Istwert in °C
float e = 0.0; // aktuelle Regeldifferenz in Prozent
float eMem = 0.0; // vorherige Regeldifferenz in Prozent

const float Kp = 30.54; // Proportionalbeiwert
const float Ki = 0.059; // Integralbeiwert Kr/Tn
//const float Kd = 600; // Differentialbeiwert

float yp = 0.0; // Stellwert P-Anteil in Prozent
float dyi = 0.0; // Stellwertaenderung I-Anteil in Prozent
float yi = 0.0; // Stellwert I-Anteil in Prozent
//float yd = 0.0; // Stellwert D-Anteil in Prozent
const float yo = 0.0; // Stellwert-Offset in Prozent
float y = 0.0; // Stellwert gesamt in Anteil von 255

void setup() {
  Serial.begin(9600);
  sensors.begin();
  pinMode(gatePin, OUTPUT);
 }
void loop() {
  if (millis() / 1000.0 >= t + dt) {
    tMem = t; // vorherige Zeit merken
    t = millis() / 1000.0; // aktuelle Zeit in s bestimmen

    sensors.requestTemperatures();
    x = sensors.getTempCByIndex(0); // aktuellen Istwert einlesen

    eMem = e; // vorherige Regeldifferenz merken
    e = 100.0 * (w - x) / R; // aktuelle Regeldifferenz berechnen in Prozent

    yp = Kp * e; // P-Anteil des Stellwerts berechnen
    dyi = Ki * e * (t - tMem); // I-Anteilaenderung des Stellwerts berechnen
    yi += dyi; // I-Anteilaenderung aufsummieren
    // I-Anteil begrenzen
    if (yi + yo < 0) {yi = -yo;}
    else if (yi + yo > 100) {yi = 100 - yo;}

    y = yp + yi + yo; // Stellwertanteile aufsummieren ohne yd!
    
    // Uebertragung des Stellwertes zum Transistor
    analogWrite(gatePin, y);
    // die aktuellen Werte werden ausgegeben
    Serial.print(t, 1); //zeit
    Serial.print(' ');
    Serial.print(x, 3); //istwert
    Serial.print(' ');
    Serial.println(y, 4); //stellwert
  }
}
