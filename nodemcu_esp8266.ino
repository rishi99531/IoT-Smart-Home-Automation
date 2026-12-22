// Smart Home web panel: NodeMCU ESP8266
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <SoftwareSerial.h>
#include "secrets.h"

SoftwareSerial unoLink(D6, D5);        // RX (from Uno pin 1), TX (to Uno pin 0)
ESP8266WebServer server(80);

String relayState = "0000";
String line;
unsigned long lastSeen = 0, lastPoll = 0;

const char PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Smart Home</title>
<style>
body{font-family:sans-serif;max-width:420px;margin:auto;padding:16px;background:#111;color:#eee}
button{width:100%;padding:18px;margin:6px 0;font-size:18px;border:0;border-radius:10px;background:#444;color:#fff}
button.on{background:#1a7f37}
</style></head><body>
<h2>Smart Home</h2><p id="msg">Connecting...</p><div id="list"></div>
<button onclick="send('ALL 1')">All ON</button>
<button onclick="send('ALL 0')">All OFF</button>
<script>
const names=['Light 1','Light 2','Light 3','Light 4'];
let state='0000';
names.forEach((n,i)=>{
  const b=document.createElement('button');
  b.onclick=()=>send('R'+(i+1)+' '+(state[i]=='1'?'0':'1'));
  list.appendChild(b);
});
async function refresh(){
  try{
    const d=await (await fetch('/status')).json();
    state=d.state;
    msg.textContent=d.online?'Controller online':'Arduino not responding';
    [...list.children].forEach((b,i)=>{
      const on=state[i]=='1';
      b.textContent=names[i]+': '+(on?'ON':'OFF');
      b.className=on?'on':'';
    });
  }catch(e){msg.textContent='NodeMCU unreachable';}
}
async function send(c){
  await fetch('/cmd',{method:'POST',body:new URLSearchParams({c})});
  setTimeout(refresh,300);
}
refresh();setInterval(refresh,2000);
</script></body></html>
)HTML";

bool allowed() {
  if (server.authenticate(WEB_USER, WEB_PASS)) return true;
  server.requestAuthentication();
  return false;
}

bool validCommand(const String &c) {
  if (c == "ALL 0" || c == "ALL 1") return true;
  return c.length() == 4 && c[0] == 'R' && c[1] >= '1' && c[1] <= '4' &&
         c[2] == ' ' && (c[3] == '0' || c[3] == '1');
}

void readLink() {
  while (unoLink.available()) {
    char c = unoLink.read();
    if (c == '\n') {
      line.trim();
      if (line.startsWith("S:") && line.length() == 6) {
        relayState = line.substring(2);
        lastSeen = millis();
      }
      line = "";
    } else if (line.length() < 16) {
      line += c;
    }
  }
}

void setup() {
  Serial.begin(115200);
  unoLink.begin(9600);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print('.'); }
  Serial.println();
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, []() {
    if (allowed()) server.send_P(200, "text/html", PAGE);
  });
  server.on("/status", HTTP_GET, []() {
    if (!allowed()) return;
    bool online = lastSeen && millis() - lastSeen < 12000;
    server.send(200, "application/json",
      "{\"state\":\"" + relayState + "\",\"online\":" + (online ? "true" : "false") + "}");
  });
  server.on("/cmd", HTTP_POST, []() {
    if (!allowed()) return;
    String c = server.arg("c");
    if (!validCommand(c)) { server.send(400, "text/plain", "Bad command"); return; }
    unoLink.println(c);
    server.send(200, "text/plain", "OK");
  });
  server.begin();
  unoLink.println("STATUS");
}

void loop() {
  server.handleClient();
  readLink();
  if (millis() - lastPoll > 5000) {
    lastPoll = millis();
    unoLink.println("STATUS");
  }
}
