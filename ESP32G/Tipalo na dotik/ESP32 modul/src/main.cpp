#include <Arduino.h>
#include "WiFi.h"
#include "WebSocketsClient.h" // Sockets - množina (s na koncu)
#include <ArduinoJson.h>

const char* ssid = "NiceTry";
const char* password = "NiceTry";

int portNumber = 8811; // preko vrat 8811 se bo esp32 povezal na node.js strežnik

const int nozicaDotika = 27;  // številka nožica, na katero je priključena žička za zaznavanje dotika

int vrednostDotika; // spremenljivka v katero bomo shranili prebrano vrednost dotika.

String dataString; 

WebSocketsClient webSocket; // objekt razreda WebSocketsClient, ki nam omogoča komunikacijo preko protokola WebSocket s strežnikom, ki teče na računalniku (node.js strežnik)

unsigned long zadnjePosiljanje = 0;    // spremenljivka

const int intervalMS = 50; // interval na koliko sekund bomo pošiljali podatke

void webSocketEvent(WStype_t type, uint8_t * payload, size_t length){
  switch(type) {
    case WStype_TEXT:
    {
    // v tem delu prenešeni string z JSON sporočilom pretvorimo v JSON objekt
    // <256> določa kapaciteto objekta doc - StaticJsonDocument doc(256); - 256 bajtov, kar je dovolj za naše potrebe
    JsonDocument doc;
    // deserializacija JSON sporočila - prenešeni string z JSON sporočilom pretvorimo v JSON objekt doc
    // sporočilo bo shranjeno v objektu doc
    DeserializationError error = deserializeJson(doc, payload, length);
    // preverimo, ali je prišlo do napake pri deserializaciji JSON sporočila
    if (error) {
      Serial.print("Napaka pri deserializaciji JSON sporočila: ");
      Serial.println(error.c_str());
      return;
    }

    char tip[40]; // spremenljivka za besedo iz JSON strukture
    memset(tip, 0, sizeof(tip)); // izbrišemo vse vrednosti iz znakovnega niza tip, da bo prazen
    strcpy(tip, doc["tipSporočila"]); // iz JSON strukture v spremenljivko tip kopiramo vrednost pod ključem "tipSporočila" | v našem primeru je tip="LED"

    if(strcmp(tip, "LED") == 0) { // če je tip sporočila "LED", potem izvedemo naslednje
      int vrednost = doc["vrednost"]; // v spremenljivko vrednost zapišemo vrednost iz JSON strukture pod ključem "vrednost" | v našem primeru je vrednost=1 ali 0
      int pin = doc["pin"]; // v spremenljivko pin zapišemo vrednost iz JSON strukture pod ključem "pin" | v našem primeru je pin=2
      if(pin==2) { // če je pin 2, potem izvedemo naslednje
        if(vrednost == 0) {
          digitalWrite(2, LOW); // na nožici 2 zapišemo nizko vrednost - LED ugasne
        } else if(vrednost == 1) {
          digitalWrite(2, HIGH); // na nožici 2 zapišemo visoko vrednost - LED zasveti
        }
      }
    }
    } // konec if stavka, ki preverja tip sporočila

      Serial.print("Prejeto sporočilo: ");
      Serial.println((char*)payload);

      default:
        break;
   
  } // konec switch stavka
} // konec funkcije webSocketEvent


void setup() {
  // put your setup code here, to run once:
  // tu zapišemo kodo, ki se bo izvedla le enkrat - nastavitve

  Serial.begin(115200); // hitrost komunikacije preko serijskega protokola

  // WiFi.mode(WIFI_STA); // nastavitev WiFi načina delovanja na "Station" (STA) - esp32 se bo obnašal kot odjemalec, ki se povezuje na WiFi omrežje
  WiFi.begin(ssid, password); // poženemo WiFi omrežje - se priklopimo

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.println("Povezovanje z WiFi omrežjem...");
  }
 
  Serial.println("Povezava z WiFi omrežjem je vzpostavljena.");
  Serial.print("IP naslov esp32 modula je: ");
  Serial.println(WiFi.localIP());

  // poženemo WebSocket strežnik in določimo "callback" funkcijo, ki se izvede ob vsakem dogodku na spletnem vtičniku (WebSocket-u)
  webSocket.begin("172.20.10.6", 8811); // povezava na node.js strežnik, ki teče na IP naslovu 192.168.1.198, preko vrat 8811

  // del, ki služi kot indikator, de je koda prenešena na modul
  digitalWrite(2, HIGH); // na nožici 2 zapišemo visoko vrednost - LED zasveti
  delay(500); // zakasnitev izvedbe programa za specificiran čas v milisekundah, 1000 ms = 1 s
  digitalWrite(2, LOW); // na nožici 2 zapišemo nizko vrednost - LED ugasne
  delay(500); // zakasnitev izvedbe programa za specificiran čas v milisekundah, 1000 ms = 1 s
  digitalWrite(2, HIGH); // na nožici 2 zapišemo visoko vrednost - LED zasveti
  delay(500); // zakasnitev izvedbe programa za specificiran čas v milisekundah, 1000 ms = 1 s
  digitalWrite(2, LOW); // na nožici 2 zapišemo nizko vrednost - LED ugasne
 
  Serial.println(WiFi.localIP());
  Serial.println(WiFi.getMode());

}

void loop() {
  // put your main code here, to run repeatedly:
  webSocket.loop(); // spremlja prisotnost klientov in posluša njihove WebSocket zahteve ("request")

  if(millis() - zadnjePosiljanje >= intervalMS){

    zadnjePosiljanje = millis();

    vrednostDotika = touchRead(nozicaDotika); // preberemo vrenost potenciometra in jo shranimo v spremenljivko

    dataString = R"({"tipSporočila":"dotik","pin":27,"vrednost":)";
    dataString = dataString + String(vrednostDotika) + "}";

    webSocket.sendTXT(dataString); // preko spletnega vtičnika na portu 8811 pošljemo vrednost potenciometra v JSON obliki
  }
    Serial.println(dataString); // da vidimo, če ima vredu strukturo

}