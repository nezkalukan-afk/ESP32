#include <Arduino.h>
#include "WiFi.h"
#include "WebSocketsClient.h" // Sockets - množina (s na koncu)
#include <ArduinoJson.h>

const char* ssid = "NiceTry";
const char* password = "NiceTry";

int portNumber = 8811; // preko vrat 8811 se bo esp32 povezal na node.js strežnik

String dataString; // spremenljivka, v katero bomo shranili sporočilo, ki ga bomo poslali preko spletnega vtičnika

const int nozicaDotika1 = 12;
const int nozicaDotika2 = 13;
const int nozicaDotika3 = 14;


int vrednostNozice1; // spremenljivka v katero bomo shranili prebrano vrednost potenciometra.
int vrednostNozice2; 
int vrednostNozice3; 

// še naše lediode:
const int ledModra = 19;
const int ledZelena = 21;
const int ledRdeca = 18;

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

  }}}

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
  webSocket.begin("192.168.1.134", 8811, "/"); // povezava na node.js strežnik, ki teče na IP naslovu 192.168.1.198, preko vrat 8811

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

  pinMode(ledModra, OUTPUT);
  pinMode(ledZelena, OUTPUT);
  pinMode(ledRdeca, OUTPUT);

  digitalWrite(ledModra, LOW);
  digitalWrite(ledZelena, LOW);
  digitalWrite(ledRdeca, LOW);

}

void loop() {
  // put your main code here, to run repeatedly:
  // tu zapišemo kodo, ki se ponavljajoče izvaja
  webSocket.loop(); // spremlja prisotnost klientov in posluša njihove WebSocket zahteve ("request")

  vrednostNozice1 = touchRead(nozicaDotika1); // preberemo vrenost potenciometra in jo shranimo v spremenljivko
  vrednostNozice2 = touchRead(nozicaDotika2); 
  vrednostNozice3 = touchRead(nozicaDotika3); 

  if (vrednostNozice1 < 40) {
    digitalWrite(ledRdeca, HIGH);
  } else {
    digitalWrite(ledRdeca, LOW);
  }
  
  if (vrednostNozice2 < 40) {
    digitalWrite(ledZelena, HIGH);
  } else {
    digitalWrite(ledZelena, LOW);
  }

  if (vrednostNozice3 < 40) {
      digitalWrite(ledModra, HIGH);
  } else {
      digitalWrite(ledModra, LOW);
  }

  if(millis() - zadnjePosiljanje >= intervalMS){

  zadnjePosiljanje = millis();


  dataString = R"({"tipSporočila":"dotik",)";

  dataString += "\"vrednostNozice1\":";
  dataString += String(vrednostNozice1);
  dataString += ",";
  

  dataString += "\"vrednostNozice2\":";
  dataString += String(vrednostNozice2);
  dataString += ",";

  dataString += "\"vrednostNozice3\":";
  dataString += String(vrednostNozice3);
  dataString += "}";
 
  webSocket.sendTXT(dataString); // preko spletnega vtičnika na portu 8811 pošljemo vrednost potenciometra v JSON obliki
  
  Serial.println(dataString); // da vidimo, če ima vredu strukturo

  delay(100);
}
}