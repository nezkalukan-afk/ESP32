#include <Arduino.h>
#include "WiFi.h"
#include "WebSocketsClient.h" // Sockets - množina (s na koncu)
#include <ArduinoJson.h>

const char* ssid = "NiceTry";
const char* password = "NiceTry";

int portNumber = 8811; // preko vrat 8811 se bo esp32 povezal na node.js strežnik

String dataString; // spremenljivka, v katero bomo shranili sporočilo, ki ga bomo poslali preko spletnega vtičnika

const int nozicaFotoupornika = 32;  // številka nožica, ki je povezana s fotoupornikom.

int vrednostFotoupornika; // spremenljivka v katero bomo shranili prebrano vrednost fotoupornika.

WebSocketsClient webSocket; // objekt razreda WebSocketsClient, ki nam omogoča komunikacijo preko protokola WebSocket s strežnikom, ki teče na računalniku (node.js strežnik)

void setup() {

Serial.begin(115200);

webSocket.begin("192.168.64.103", 8811); 
  
pinMode(2, OUTPUT);
pinMode(12, OUTPUT);
pinMode(13, OUTPUT);
digitalWrite(2, HIGH);
delay(500);
digitalWrite(12, HIGH);
delay(500);
digitalWrite(13, HIGH);
delay(500);
digitalWrite(13, LOW);

  Serial.println(WiFi.localIP());
  Serial.println(WiFi.getMode());


// ko damo vrednosr 0 in vrednost 1 s tem prižgemo in ugašamo LEDICO.
// imamo gumb pošljiJSON sporočilo
// potem nam pa prikaže vrednost fotoupornika, ki ga potrebujemo kalibrirati, tako da se lahko prikaže lepo jasno kdaj je ledica prižgana ali ugasnjena



}
void loop() {
  vrednostFotoupornika = analogRead(nozicaFotoupornika); // preberemo vrenost potenciometra in jo shranimo v spremenljivko
  Serial.println(vrednostFotoupornika); // izpišemo vrednost potenciometra preko serijeskega vmesnika.
  
  delay(200); // zakasnitev izvedbe programa čas v milisekundah
  webSocket.loop(); // spremlja prisotnost klientov in posluša njihove WebSocket zahteve ("request")
  
  vrednostFotoupornika = analogRead(nozicaFotoupornika); // preberemo vrenost potenciometra in jo shranimo v spremenljivko

  dataString = R"({"tipSporočila":"fotoupornik","pin":32,"vrednost":)";
  dataString = dataString + String(vrednostFotoupornika) + "}";

  webSocket.sendTXT(dataString); // preko spletnega vtičnika na portu 8811 pošljemo vrednost potenciometra v JSON obliki

  Serial.println(dataString); // da vidimo, če ima vredu strukturo

  delay(100);

}
pinMode(2, OUTPUT);
pinMode(12, OUTPUT);
pinMode(13, OUTPUT);
digitalWrite(2, HIGH);
delay(500);
digitalWrite(12, HIGH);
delay(500);
digitalWrite(13, HIGH);
delay(500);
digitalWrite(13, LOW);

Serial.println(Wifi.localIP);
Serial.println(Wifi.localIP);


_____________
imamo ubistvu if zanko in sicer:
if(pin==2)
če vrednost je = 0
digitalwrite (2, HIGH);  // nekej takega naredi za rešitev.
če je vrednost = 1
digitalwrite (2, low);

if(pin==13)



if(pin==)

// profesor je dal še eno lediodo na pin 21.
za fotoupornik mora bit modra zelena in rdeča. Ker drugače ni prava napetost.