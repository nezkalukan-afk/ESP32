import * as http from 'http';
import express from 'express';
import ip from 'ip';
import path from 'path';
import { join, dirname} from 'path';
import { fileURLToPath } from 'url';
const __dirname = dirname(fileURLToPath(import.meta.url))

import WebSocket, { WebSocketServer } from 'ws';
import { allowedNodeEnvironmentFlags } from 'process';

const app = express();

const wss1 = new WebSocketServer({port:8888}); // port 8888 bo ves čas odprt, preko porta poteka dvosmerna povezava // povezava med Chrome brskalnikom in node.js strežnikom
const wss2 = new WebSocketServer({port:8811});

const server = http.createServer(app).listen(80);

app.get('/', function(req, res){
    res.sendFile(path.join(__dirname + '/fotoupornik_in_LED01.html'));
});

// funkcija za posredovanje sporočil vsem aktivnim klientom na vtičniku wss2 - port 8888 - Chrome
wss1.broadcast = function broadcast(data){ // broadcast na Chrome kliente
    wss1.clients.forEach(function each(client){ // za vsakega klienta, ki je povezan na wss1, izvedi funkcijo
        if(client.readyState === WebSocket.OPEN){
            client.send(data);  // pošlji sporočilo vsem crhrome klientom, ki so povezani na wss1, t.j. vsem Chrome klientom
        }
    });
}

// funkcija za posredovanje sporočil vsem aktivnim klientom na vtičniku wss2 - port 8811
wss2.broadcast = function broadcast(data){ // broadcast za esp32 kliente
    wss2.clients.forEach(function each(client){
        if(client.readyState === WebSocket.OPEN){
            client.send(data);
        }
    });
}


// **************************************************************
// Brskalnik Chrome(klient) priključen na wss1, vrata 8888
// **************************************************************
wss1.on('connection', function(ws, req){
    console.log("Klient - brsklanik Chrome se je povezal z dvosmerno povezavo prek vrat 8888.");
    ws.on('message', function(msgString){;   // sporočilo dobimo na stran strežnika kot string, t.j.msgString
        console.log("Sporočilo prejeto, vsebina: " + msgString);

        var msg = JSON.parse(msgString); // msg je sedaj JSON objekt; s funkcijo parse razčlenimo string, ki smo ga poslali iz html strani klienta
        
        switch(msg.tipSporočila){
            case "LED":
                funkcijaLED(msg); // v primeru da je tip sporočila iz Chrome klienta "LED", poženemo funkcijo funkcijaLED
            break;
            }
    });
});  // Konec wss1.on('connection'...);

// **************************************************************
// esp32 priključen na wss2, vrata 8811
// **************************************************************
wss2.on('connection', function(ws, req){
    console.log("ESP32 se je povezal z dvosmerno povezalno preko vrat 8811.");
    ws.on('message', function(msgString){;   // sporočilo dobimo na stran strežnika kot string, t.j.msgString
        console.log("Sporočilo iz ESP32 prejeto, vsebina: " + msgString);

        let msg = JSON.parse(msgString); // msg je sedaj JSON objekt; s funkcijo parse razčlenimo string, ki smo ga poslali iz html strani klienta
        switch(msg.tipSporočila){
            case "fotoupornik":
                funkcijaFotoupornik(msg); // v primeru da je tip sporočila iz Chrome klienta "tipka", poženemo funkcijo funkcijo Potenciometer
            break;
            }
    });
});  // Konec wss1.on('connection'...);

console.log('Strežnik je zagnan');
console.log('IP=' + ip.address()); //IP naslov je določen s pomočjo knjižnice

function funkcijaFotoupornik(msg){ // če je tip sporočila LED
    wss1.broadcast(JSON.stringify(msg)); // "broad-castamo" po vseh esp-jih - JSON sporočilo posredujemo naprej
}
function funkcijaLED(msg){ // če je tip sporočila LED
    wss2.broadcast(JSON.stringify(msg)); // "broad-castamo" po vseh esp-jih - JSON sporočilo posredujemo naprej
}

