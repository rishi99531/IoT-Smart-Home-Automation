# Wiring diagram

```mermaid
flowchart LR
  HC[HC-06] -- "TXD to D10" --> UNO[Arduino Uno]
  UNO -- "D11 to RXD (divider)" --> HC
  ESP[NodeMCU ESP8266] -- "D5 to pin 0" --> UNO
  UNO -- "pin 1 to D6 (divider)" --> ESP
  UNO -- "D4-D7 to IN1-IN4" --> RELAY[4-channel relay]
  RELAY --> B[4 light bulbs]
```

Power and ground connections are listed in the main README. Join all grounds.
