#include <Arduino.h>
#include "WiFi.h"
#include "WebSocketsClient.h" // Sockets - množina (s na koncu)
#include <ArduinoJson.h>

const char* ssid = "NiceTry";
const char* password = "NiceTry";

int portNumber = 8811; // preko vrat 8811 se bo esp32 povezal na node.js strežnik

String dataString; // spremenljivka, v katero bomo shranili sporočilo, ki ga bomo poslali preko spletnega vtičnika
String status; 

const int nozicaPotenciometra = 34;  // številka nožica, ki je povezana s potenciometrom.
// še naše lediode:
const int ledModra = 19;
const int ledZelena = 21;
const int ledRdeca = 18;

int vrednostPotenciometra; // spremenljivka v katero bomo shranili prebrano vrednost potenciometra.

WebSocketsClient webSocket; // objekt razreda WebSocketsClient, ki nam omogoča komunikacijo preko protokola WebSocket s strežnikom, ki teče na računalniku (node.js strežnik)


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

  vrednostPotenciometra = analogRead(nozicaPotenciometra); // preberemo vrenost potenciometra in jo shranimo v spremenljivko

  if (vrednostPotenciometra > 2048 * 1.05) {
    digitalWrite(ledRdeca, HIGH);
    digitalWrite(ledZelena, LOW);
    digitalWrite(ledModra, LOW);
    status = "previsoko";
}
else if (vrednostPotenciometra >= 2048 * 0.95) {
    digitalWrite(ledRdeca, LOW);
    digitalWrite(ledZelena, HIGH);
    digitalWrite(ledModra, LOW);
    status = "v redu";
}
else {
    digitalWrite(ledRdeca, LOW);
    digitalWrite(ledZelena, LOW);
    digitalWrite(ledModra, HIGH);
    status = "prenizko";
}

  Serial.println(vrednostPotenciometra);

  dataString = R"({"tipSporočila":"potenciometer","pin":34,"vrednost":)";
  dataString = dataString + String(vrednostPotenciometra);
  dataString = dataString + ",\"status\":\"" + status + "\"}";

  webSocket.sendTXT(dataString); // preko spletnega vtičnika na portu 8811 pošljemo vrednost potenciometra v JSON obliki

  Serial.println(dataString); // da vidimo, če ima vredu strukturo

  delay(100);
}