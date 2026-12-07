#include <Arduino.h>
#include "WiFi.h"
 // Na nožico 34 je priključena srednja nožica potenciometra.
 // to je analogni vhod - ADC - analogni digitalni pretvornik - omogoča pretvorbo napetosti na nožici v digitalno vrednost
 // 12 bitne resolucije, kar pomeni, da lahko pretvorimo nametosti v območju od 0 - 3,3 volta v digitalno območje
 // od nič do 4095 (je 2 ^12 vrednosti - t.j. 4096 različnih vrednosti, vključno z 0).
const int nozicaPotenciometra = 34;  // številka nožica, ki je povezana s potenciometrom.

int vrednostPotenciometra; // spremenljivka v katero bomo shranili prebrano vrednost potenciometra.


void setup() {
  // put your setup code here, to run once:
  // tu zapišemo kodo, ki se bo izvedla le enkrat - nastavitve
  Serial.begin(115200);

  Serial.println("testiranje delovanje potenciometra na nožici 34.");


  // del, ki služi kot indikator, da je koda prenešena na modul
  pinMode(2, OUTPUT); // nožica št. 2 bo delovala kot izhod
  digitalWrite(2, HIGH);
  delay(750);
  digitalWrite(2, LOW);
  delay(750);
  digitalWrite(2, HIGH);
  delay(750);
  digitalWrite(2, LOW);
}
void loop() {
  vrednostPotenciometra = analogRead(nozicaPotenciometra); // preberemo vrenost potenciometra in jo shranimo v spremenljivko
  Serial.println(vrednostPotenciometra); // izpišemo vrednost potenciometra preko serijeskega vmesnika.
  delay(200); // zakasnitev izvedbe programa čas v milisekundah
}