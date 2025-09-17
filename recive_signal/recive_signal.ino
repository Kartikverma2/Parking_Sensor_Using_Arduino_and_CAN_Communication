#include <mcp_can.h>
#include <SPI.h>

#define CAN0_INT 2        // MCP2515 module interrupt pin connected to Arduino digital pin 2
MCP_CAN CAN0(10);         // MCP2515 module CS pin connected to Arduino pin 10

//setup for tft didplay and buzzer
const int beep = 6;
unsigned long previousMillis = 0;
unsigned long beepInterval = 0;
bool buzzerState = LOW;

#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7735.h> // Hardware-specific library for ST7735
#include <SPI.h>

#define TFT_CS     9
#define TFT_RST    -1  // Or set to -1 and connect to Arduino RESET pin
#define TFT_DC     8

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

const int backlitpin = 3;
unsigned int distance;
void setup() {
  Serial.begin(115200);
  
  if (CAN0.begin(MCP_ANY, CAN_500KBPS, MCP_8MHZ) == CAN_OK) {
    Serial.println("CAN init success");
  } else {
    Serial.println("CAN init fail");
    while (1);
  }
  
  CAN0.setMode(MCP_NORMAL); // Normal mode for CAN communication
  pinMode(CAN0_INT, INPUT);

  pinMode(beep, OUTPUT);
  pinMode(backlitpin, OUTPUT);
  digitalWrite(backlitpin, HIGH);
  tft.initR(INITR_GREENTAB);// <-- This is required to initialize your display
  tft.fillScreen(ST77XX_BLACK);
}

void loop() {
  if (!digitalRead(CAN0_INT)) {  // Interrupt pin is low, data available
    long unsigned int rxId;
    unsigned char len = 0;
    unsigned char rxBuf[8];

    if (CAN0.readMsgBuf(&rxId, &len, rxBuf) == CAN_OK) {
      Serial.print("Received ID: 0x");
      Serial.println(rxId, HEX);
      Serial.print("Data: ");
      for (int i = 0; i < len; i++) {
        Serial.print(rxBuf[i], HEX);
        Serial.print(" ");
      }
      Serial.println();

      // Example: Decode 2 byte distance data sent
      if (len >= 2) {
        distance = (rxBuf[0] << 8) | rxBuf[1];
        Serial.print("Distance: ");
        Serial.print(distance);
        Serial.println(" cm");

        long duration=(distance * 58);

  if (duration >= 20300) {
    Serial.println("Error: Out of range");
    digitalWrite(beep, LOW);// Turn buzzer off if no reading
    return;
  } else if (distance <= 5) {
    digitalWrite(beep, HIGH);  // Continuous beep
    tftdisplay(1);
  } else if (distance <= 10) {
    beepInterval = 200;
    tftdisplay(2);
  } else if (distance <= 15) {
    beepInterval = 500;
    tftdisplay(3);
  } else {
    beepInterval = 0;
    digitalWrite(beep, LOW);  // No beep if distance > 15 cm
    tftdisplay(4);
  }
  
  unsigned long currentMillis = millis();
  
  if (beepInterval > 0 && distance > 5) {
    if (currentMillis - previousMillis >= beepInterval) {
      previousMillis = currentMillis;
      buzzerState = !buzzerState;
      digitalWrite(beep, buzzerState);
    }
  }
      }
    } else {
      Serial.println("Failed to read CAN message");
    }
  }
  
}


void tftdisplay(int i){
  tft.fillScreen(ST77XX_BLACK);
  if(i == 1){
    //tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(20, 40);
    tft.setTextSize(2);
    tft.setTextColor(0xF800);//red
    tft.println("Stop");
  }
  else if(i == 2){
    //tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(20, 40);
    tft.setTextSize(2);
    tft.setTextColor(0xFD20);//orange
    tft.println("Warning");
  }
  else if(i == 3){
    //tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(20, 40);
    tft.setTextSize(2);
    tft.setTextColor(0xFFE0);//yellow
    tft.println("Warning");
  }
  else{
    //tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(20, 40);
    tft.setTextSize(2);
    tft.setTextColor(0x07E0);//green
    tft.println("Safe");
  }

  // Print the distance values
  tft.print(distance);
  tft.println(" cm");
}