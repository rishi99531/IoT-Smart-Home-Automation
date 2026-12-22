// Smart Home controller: Arduino Uno/Nano + 4-channel relay
// Commands (one per line): R1 1 | R1 0 | ALL 1 | ALL 0 | STATUS
#include <SoftwareSerial.h>
#include <string.h>

SoftwareSerial bt(10, 11);          // RX (from HC-06 TXD), TX (to HC-06 RXD)

const byte RELAY_PINS[] = {4, 5, 6, 7};
const byte COUNT = 4;
const byte ON_LEVEL  = LOW;         // swap these two for active-HIGH relay boards
const byte OFF_LEVEL = HIGH;
bool state[COUNT] = {false, false, false, false};

struct LineReader {
  char buf[16];
  byte len;
  bool overflow;
};
LineReader wifiLine, btLine;

void sendStatus(Stream &out) {
  out.print(F("S:"));
  for (byte i = 0; i < COUNT; i++) out.print(state[i] ? '1' : '0');
  out.println();
}

void setRelay(byte i, bool on) {
  state[i] = on;
  digitalWrite(RELAY_PINS[i], on ? ON_LEVEL : OFF_LEVEL);
}

void handle(const char *cmd, Stream &src) {
  if (strcmp(cmd, "STATUS") == 0) {
    sendStatus(src);
    return;
  }
  if (strcmp(cmd, "ALL 1") == 0 || strcmp(cmd, "ALL 0") == 0) {
    for (byte i = 0; i < COUNT; i++) setRelay(i, cmd[4] == '1');
  } else if (strlen(cmd) == 4 && cmd[0] == 'R' && cmd[1] >= '1' && cmd[1] <= '4' &&
             cmd[2] == ' ' && (cmd[3] == '0' || cmd[3] == '1')) {
    setRelay(cmd[1] - '1', cmd[3] == '1');
  } else {
    src.println(F("ERR"));
    return;
  }
  sendStatus(Serial);               // keep the web page in sync
  sendStatus(bt);                   // keep the phone in sync
}

void readFrom(Stream &s, LineReader &r) {
  while (s.available()) {
    char c = s.read();
    if (c == '\r') continue;
    if (c == '\n') {
      r.buf[r.len] = '\0';
      if (!r.overflow && r.len > 0) handle(r.buf, s);
      r.len = 0;
      r.overflow = false;
    } else if (r.len < sizeof(r.buf) - 1) {
      r.buf[r.len++] = toupper(c);
    } else {
      r.overflow = true;
    }
  }
}

void setup() {
  for (byte i = 0; i < COUNT; i++) {
    digitalWrite(RELAY_PINS[i], OFF_LEVEL);  // set level first to avoid a click at boot
    pinMode(RELAY_PINS[i], OUTPUT);
  }
  Serial.begin(9600);               // NodeMCU link
  bt.begin(9600);                   // HC-06 default
}

void loop() {
  readFrom(Serial, wifiLine);
  readFrom(bt, btLine);
}
