#include <mcp_can.h>
#include <SPI.h>

#define CAN0_INT 2
MCP_CAN CAN0(10);  // CS pin

const int trigPin = 7;
const int echoPin = 8;

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  if (CAN0.begin(MCP_ANY, CAN_500KBPS, MCP_8MHZ) == CAN_OK)
    Serial.println("CAN init success");
  else {
    Serial.println("CAN init fail");
    while (1);
  }
  CAN0.setMode(MCP_NORMAL);
  pinMode(CAN0_INT, INPUT);
}


void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  int distance = duration/58;
  //unsigned int distance = getDistance();
  byte data[2];
  data[0] = (distance >> 8) & 0xFF;
  data[1] = distance & 0xFF;

  CAN0.sendMsgBuf(0x100, 0, 2, data);
  byte sndStat = CAN0.sendMsgBuf(0x100, 0, 2, data);
  
  Serial.print("Distance Sent: ");
  Serial.println(distance);

  delay(100);
}
