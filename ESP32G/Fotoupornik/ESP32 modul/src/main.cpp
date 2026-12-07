#include <Arduino.h>
#include "WiFi.h"
#include "WebSocketsClient.h" // Sockets - množina (s na koncu)
#include <ArduinoJson.h>

const char* ssid = "NiceTry";
const char* password = "NiceTry";

int portNumber = 8811; // preko vrat 8811 se bo esp32 povezal na node.js strežnik

String dataString; 

const int nozicaFotoupornika = 32;  // Na nožico 32 je priključen fotouppornik (srednji kontakt delilnika napetosti)
 // fotoupornik - 5k6upornik). 
int vrednostFotoupornika = 0; // spremenljivka v katero bomo shranili prebrano vrednost fotoupornika.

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
  webSocket.begin("192.168.64.103", 8811); // povezava na node.js strežnik, ki teče na IP naslovu 192.168.1.198, preko vrat 8811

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
  // tu zapišemo kodo, ki se ponavljajoče izvaja

  webSocket.loop(); // spremlja prisotnost klientov in posluša njihove WebSocket zahteve ("request")
  
  vrednostFotoupornika = analogRead(nozicaFotoupornika); // preberemo vrenost potenciometra in jo shranimo v spremenljivko

  dataString = R"({"tipSporočila":"fotoupornik","pin":32,"vrednost":)";
  dataString = dataString + String(vrednostFotoupornika) + "}";

  webSocket.sendTXT(dataString); // preko spletnega vtičnika na portu 8811 pošljemo vrednost potenciometra v JSON obliki

  Serial.println(dataString); // da vidimo, če ima vredu strukturo

  delay(100);
}