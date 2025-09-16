#include <IRremote.h> // >v3.0.0
                                            
#define PIN_SEND 3

void setup()  
{  
  IrSender.begin(PIN_SEND); // Initializes IR sender
}  
                               
void loop()  
{ 
  digitalWrite(LED_BUILTIN, HIGH);
  IrSender.sendNEC(0x0102, 0x34, 0); // the address 0x0102 with the command 0x34 is sent 
  delay(250); // wait for one second
  digitalWrite(LED_BUILTIN, LOW);
  delay(250);
}  