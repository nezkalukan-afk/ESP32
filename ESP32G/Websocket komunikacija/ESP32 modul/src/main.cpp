#include <Arduino.h>
#include "WiFi.h"
#include "WebServer.h"
#include "WebSocketsServer.h" // knjižnica za spletne vtičnike (WebSockets) . Sockets - množina

const char* ssid = "NiceTry";
const char* password = "NiceTry";

// port 80 je prednastavljeni por t za posredovanje html strani
WebServer server(80); // objekt razreda WebServer (http PORT, 80 je prednastavljeni port oz. vrata)

// na vratih 81 bomo ustvarili spletni vtičnik WebSocketsServer
WebSocketsServer webSocket = WebSocketsServer(81);  // objekt razred aWebSocketServer (websocket PORT, 81 je prednastavljen port oz. vrata).

uint8_t LED1pin = 2;
bool LED1status = LOW; // boolean spremenljivka za stanje na portu

String HTML0 = "<!DOCTYPE html>\n\
<htmllang='sl'>\n\
    <head>\n\
        <meta charset='UTF-8'>\n\
        <meta name='viewport' content='width=device-width, initial-scale=1.0'>\n\
        <title>ESP32</title>\n\
    </head>\n\
    <body>\n\
        <h2>Primer s spletnim vtičnikom WebSocket na portu 81</h2>\n\
        <button onclick='prižgi1()'>Prižgi LED</button>\n\
        <button onclick='ugasni1()'>Ugasni LED</button>\n\
        <script>\n\
            let povezava = new WebSocket('ws://192.168.50.166:81/');\n\
            function prižgi1(){\n\
                povezava.send('1');\n\
            }\n\
            function ugasni1(){\n\
                povezava.send('0');\n\
            }\n\
        </script>\n\
    </body>\n\
</html>";


void handle_root()
{ // če dobimo zahtevo na strežnik ("request")
  server.send(200, "text/html; charset=utf-8", HTML0); // strežnik pošlje klientu kot odziv "response"
// String "Pozdravljen svet iz esp32!"
}

void handle_NotFound()
{ // V primeru, da ne najdemo spletne strani, npr. če bi vpisali /abc
  server.send(200, "text/html", "Spletna stran ni bila najdena."); // klientu sporočimo, da spletna stran ni bila najdena na našem strežniku.
}

//************************************************************************* 
// Definicja funkcija onWebSocketEvent, ki se izvede kadarkoli dobiom sporočilo preko spletnega vtičnika
// preko WebSocket-a (oz. se dogodi dogodek "event" na spletnem vtičniku)
//************************************************************************** 

void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length){    // identifikator klienta - lahko jih imamo več [0], [1], [2], ... tip dogodka, sporočilo - payload in dolžino našega sporočila - paylooad 
  // določimo funkcionalnost glede na tip dogodka na spletnem vtičniku (WebSocket-u)
  switch (type){
  case WStype_DISCONNECTED:
  {
    Serial.printf("[%u] Klient odklopljen!\n", num); // izpišemo na serijski monitor, da se je klien odklopil.
  }
  break;

case WStype_CONNECTED:
    {
      IPAddress ip = webSocket.remoteIP(num);
      Serial.printf("[%u] Klient povezan iz IP naslova ", num);
     
    }

  case WStype_TEXT:
  {
    Serial.printf("[%u] Prejeto sporočilo: %s\n", num, payload);
    String znak = String((char) payload[0]);    //char je konverzija iz tega našega payloada. Tale 0 je prvi znak v stringu in smo ga spravili v besedilu.
  
    Serial.println(znak); // izpišemo vsebino sporočila, ki smo ga prejeli preko spletnega vtičnika . s tem smo prvi znak izbrisali iz payloada. Lahko bi prenesli tudi neko daljše sporočilo.
    
    if(znak == "1")
    {
      digitalWrite(LED1pin, HIGH);
    }
    if(znak == "0")
    {
      digitalWrite(LED1pin, LOW);
    }
  
  }
      break;

      default:
      break;
  }
}
void setup() {
  // put your setup code here, to run once:
  // tu zapišemo kodo, ki se bo izvedla le enkrat - nastavitve
  pinMode(LED1pin, OUTPUT);
  delay(100);
  
  Serial.begin(115200); // hitrost komunikacije preko serijskega protokola
 
  WiFi.begin(ssid, password); // poženemo WiFi omrežje - se priklopimo
 
  while(WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.println("Povezovanje z WiFi omrežjem...");
  }
  
  Serial.println("Povezava z WiFi omrežjem je vzpostavljena.");
  Serial.print("IP naslov esp32 modula je: ");
  Serial.println(WiFi.localIP());
 
  server.on("/", handle_root); // ko vpišemo v brskalnik http://192.168.64.114/ + Enter strežnik to zazna kot "request" in na ta "request" (zahtevo) sproži funkcijo handle_root, ki posreduje "response" (odgovor) oz. server.send(200, "text/html", "Pozdrav");
  server.onNotFound(handle_NotFound);   // V primeru, da spletne strani ni na strežniku, izpišemo obvestilo, da strani ne najdemo
  server.begin(); // zagon spletnega HTTP strežnika

  // Poženemo WebSocket strežnik in določimo "callback" funkcijo, ki se izvede ob vakem spletnem vtičniku
  webSocket.begin();
  webSocket.onEvent(onWebSocketEvent);
  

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
  
  webSocket.loop();
}