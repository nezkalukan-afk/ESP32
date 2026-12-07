#include <Arduino.h>
#include "WiFi.h"
#include "WebServer.h"
#include <WiFiAP.h>

const char* ssid = "NiceTry";
const char* password = "NiceTry";

// port 80 je prednastavljeni por t za posredovanje html strani
WebServer server(80); // objekt razreda WebServer (http PORT, 80 je prednastavljeni port oz. vrata)
// vsebina HTML srtani, ki se bo posredovala iz našega esp spletnega strežnika na brskalnik klienta
// vrednost porta posredujemo kot argument konstruktorja
uint8_t LED1pin = 2;
bool LED1status = LOW;

String HTML0 = "<!DOCTYPE html>\
<html>\
    <head>\
        <meta charset='UTF-8'>\
        <meta name='viewport' content='width=device-width, initial-scale=1.0, user-scalable=no'>\
        <style>\
            html {font-family: Helvetica; text-align: center;}\
            body {margin-top: 50px;}\
            h1 {color: #444444; margin: 50px auto 30px;}\
            h3 {color: #444444; margin-bottom: 50px;}\
            .gumb{background-color: #3499db; display: block; width: 200px; color: white; padding: 13px 30px; text-decoration: none; font-size: 25px; margin: 0px auto 35px; cursor: pointer; border-radius: 4px; border: none;}\
            p {font-size: 16px; color: #222222; margin-bottom: 10px;}\
        </style>\
    </head>\
    <body>\
        <h1>ESP32 spletni strežnik</h1>\
        <h3>Priklop na WiFi usmerjevalnik.</h3>\
        <a class='gumb' href='/1'>Prižgi LED</a>\
        <a class='gumb' href='/0'>Ugasni LED</a>\
        <p>Prejet ukaz za izklop LED diode.</p>\
        <hr>\
    </body>\
</html>";

String HTML1 = "<!DOCTYPE html>\
<html>\
    <head>\
        <meta charset='UTF-8'>\
        <meta name='viewport' content='width=device-width, initial-scale=1.0, user-scalable=no'>\
        <style>\
            html {font-family: Helvetica; text-align: center;}\
            body {margin-top: 50px;}\
            h1 {color: #444444; margin: 50px auto 30px;}\
            h3 {color: #444444; margin-bottom: 50px;}\
            .gumb{background-color: #3499db; display: block; width: 200px; color: white; padding: 13px 30px; text-decoration: none; font-size: 25px; margin: 0px auto 35px; cursor: pointer; border-radius: 4px; border: none;}\
            p {font-size: 16px; color: #222222; margin-bottom: 10px;}\
        </style>\
    </head>\
    <body>\
        <h1>ESP32 spletni strežnik</h1>\
        <h3>Priklop na WiFi usmerjevalnik.</h3>\
        <a class='gumb' href='/1'>Prižgi LED</a>\
        <a class='gumb' href='/0'>Ugasni LED</a>\
        <p>Prejet ukaz za vklop LED diode.</p>\
        <hr>\
    </body>\
</html>";

String HTML3 ="<!DOCTYPE html>\
<html>\
    <head>\
        <meta charset='UTF-8'>\
        <meta name='viewport' content='width=device-width, initial-scale=1.0, user-scalable=no'>\
        <style>\
            html {font-family: Helvetica; text-align: center;}\
            body {margin-top: 50px;}\
            h1 {color: #444444; margin: 50px auto 30px;}\
            h3 {color: #444444; margin-bottom: 50px;}\
            .gumb{background-color: #3499db; display: block; width: 200px; color: white; padding: 13px 30px; text-decoration: none; font-size: 25px; margin: 0px auto 35px; cursor: pointer; border-radius: 4px; border: none;}\
            p {font-size: 16px; color: #222222; margin-bottom: 10px;}\
        </style>\
    </head>\
    <body>\
        <h1>ESP32 spletni strežnik</h1>\
        <h3>Priklop na WiFi usmerjevalnik.</h3>\
        <a class='gumb' href='/1'>Prižgi LED</a>\
        <a class='gumb' href='/0'>Ugasni LED</a>\
        <p>HTTP strežnik je zagnan.</p>\
        <hr>\
    </body>\
</html>";

// **********************************************
// Definicija funkcij glede na zahtevo uporabnika
// **********************************************

void handle_root(){ // če dobimo zahtevo na strežnik ("request")
  server.send(200, "text/html; charset=utf-8", HTML3); // strežnik pošlje klientu kot odziv "response"
// String "Pozdravljen svet iz esp32!"
                                                               // HTML v argumentu je spremenjivka tipa String
                                                               // v teh spremenljivki je spravljena naša spletna stran
                                                               // koda 200 predstavlja standardni odziv za uspešno HTTP zahtevo - OK
}

  void handle_led1on(){
    LED1status = HIGH;
    Serial.println("GPIO2 Status: ON");
    server.send(200, "text/html", HTML1); // klientu sporočimo, da je zahteva za vklop prejeta - spletna stran je v spremenljivki HTML1
  }

   void handle_led1off(){
    LED1status = LOW;
    Serial.println("GPIO2 Status: OFF");
    server.send(200, "text/html", HTML0); // klientu sporočimo, da je zahteva za izklop prejeta - spletna stran je v spremenljivki HTML0
  }

   void handle_NotFound(){ // V primeru, da ne najdemo spletne strani, npr. če bi vpisali /abc
    server.send(200, "text/html", "Spletna stran ni bila najdena."); // klientu sporočimo, da spletna stran ni bila najdena na našem strežniku.
   }
void setup() {
  // put your setup code here, to run once:
  // tu zapišemo kodo, ki se bo izvedla le enkrat - nastavitve
  pinMode(LED1pin, OUTPUT);
  delay(100);
  
  Serial.begin(115200); // hitrost komunikacije preko serijskega protokola
 
  // Vzpostavimo programske dostopne točke - "Soft Access Point AP"
  // "software enabled access point" npr. računlnik ki ni bil zasnovan
  // kot dostopna točka postane z ustreznim promramom dostopna točka
  // ESP32 se spremeni v dostopno točko
  WiFi.softAP(ssid, password);
  delay(100); // zakasnitev za vzpostavitev dostopne točke
  
  Serial.println("Vzpostavitev programske dostopne točke na ESP32_nl");
  Serial.print("IP naslov esp32_nl dostopne točke je: ");
  Serial.println(WiFi.softAPIP());  // Prednastavljeni IP naslov je sicer 192.168.4.1
 
  server.on("/", handle_root); // ko vpišemo v brskalnik http://172.20.10.4/ + Enter strežnik to zazna kot "request" in na ta "request" (zahtevo) sproži funkcijo handle_root, ki posreduje "response" (odgovor) oz. server.send(200, "text/html", "Pozdrav");
  server.on("/0", handle_led1off); // Če klient vpiše /0 se izvede funkcija hadle_led1off
  server.on("/1", handle_led1on); // Če klient vpiše /1 se izvede funkcija hadle_led1on
  server.onNotFound(handle_NotFound);   // V primeru, da spletne strani ni na strežniku, izpišemo obvestilo, da strani ne najdemo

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
  if(LED1status) {
    digitalWrite(LED1pin, HIGH);
  }
  else {
    digitalWrite(LED1pin, LOW);
  }

  delay(4);
}