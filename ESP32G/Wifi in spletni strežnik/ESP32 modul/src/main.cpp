#include <Arduino.h>
#include "WiFi.h"
#include "WebServer.h"


const char* ssid = "NiceTry";
const char* password = "NiceTry";

// port 80 je prednastavljeni por t za posredovanje html strani
WebServer server(80); // objekt razreda WebServer (http PORT, 80 je prednastavljeni port oz. vrata)
// vsebina HTML srtani, ki se bo posredovala iz našega esp spletnega strežnika na brskalnik klienta
// tu lahko dodamo tudi CSS
// naša spletna stran bo sprevljena v spremenljivki HTML sipa String
String HTML = "<!DOCTYPE html>\n\
<html>\n\
     <head>\n\
        <meta charset='UTF-8'>\n\
    </head>\n\
    <body>\n\
        <h1>Pozdravljen svet na križišču tehnologij</h1>\n\
    </body>\n\
</html>";

void handle_root(){ // če dobimo zahtevo na strežnik ("request")
  server.send(200, "text/html; charset=utf-8", HTML); // strežnik pošlje klientu kot odziv "response"
// String "Pozdravljen svet iz esp32!"
                                                               // HTML v argumentu je spremenjivka tipa String
                                                               // v teh spremenljivki je spravljena naša spletna stran
                                                               // koda 200 predstavlja standardni odziv za uspešno HTTP zahtevo - OK
}
void setup() {
  // put your setup code here, to run once:
  // tu zapišemo kodo, ki se bo izvedla le enkrat - nastavitve
  Serial.begin(115200); // hitrost komunikacije preko serijskega protokola
 
  WiFi.begin(ssid, password); // poženemo WiFi omrežje - se priklopimo
 
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.println("Povezovanje z WiFi omrežjem...");
  }
  
  Serial.println("Povezava z WiFi omrežjem je vzpostavljena.");
  Serial.print("IP naslov esp32 modula je: ");
  Serial.println(WiFi.localIP());
 
  server.on("/", handle_root); // ko vpišemo v brskalnik http://172.20.10.4/ + Enter strežnik to zazna kot "request" in na ta "request" (zahtevo) sproži funkcijo handle_root, ki posreduje "response" (odgovor) oz. server.send(200, "text/html", "Pozdrav");
  server.begin(); // zagon strežnika
  Serial.print("HTTP stežnik je zagnan, vpišite IP naslov v brskalnik");
  delay(500);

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
  // put your main code here, to run repeatedly:
  // tu zapišemo kodo, ki se ponavljajoče izvaja
  server.handleClient(); // spremlja prisotnost klientov in posluša njihove HTML zahteve ("request")
  delay(4);
}