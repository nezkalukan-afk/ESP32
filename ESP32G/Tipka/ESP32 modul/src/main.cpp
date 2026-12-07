#include <Arduino.h>
#include "WiFi.h"

int trenutnoStanje;  // trenutnoStanje na našem vhodnem PIN-u(18), ki je povezan s tipko
const int BUTTON_PIN = 18; // številka nožice, ki je povezana s tipko 

void setup() {
  // put your setup code here, to run once:
  // tu zapišemo kodo, ki se bo izvedla le enkrat - nastavitve
  Serial.begin(115200);

  Serial.println("testiranje delovanje tipke na nožici 18");


  // del, ki služi kot indikator, da je koda prenešena na modul
  pinMode(2, OUTPUT); // nožica št. 2 bo delovala kot izhod
  pinMode(BUTTON_PIN, INPUT); // nožica št. 18 bo delovala kot vhod
  digitalWrite(2, HIGH);
  delay(750);
  digitalWrite(2, LOW);
  delay(750);
  digitalWrite(2, HIGH);
  delay(750);
  digitalWrite(2, LOW);
}
void loop() {
  trenutnoStanje= digitalRead(BUTTON_PIN); // spreberemo stanje na nožizi 18 in ga shranimo v spremenljivko
  if(trenutnoStanje == HIGH) {
    Serial.println("Tipka je pritisnjena.");
    digitalWrite(2, HIGH);
  } else {
    Serial.println("Tipka ni pritisnjena");
    digitalWrite(2, LOW);
  }
}