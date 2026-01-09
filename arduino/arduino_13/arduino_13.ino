#include <XBee.h>
#include <LiquidCrystal.h>

XBee xbee = XBee();
Rx64Response rx = Rx64Response() ;
Tx64Request tx;
XBeeAddress64 addr;
uint8_t sdata[30] ;
uint8_t* rdata;

LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

void setup() {
	pinMode(13, OUTPUT);

	delay(100);
	Serial.begin(38400);
	xbee.setSerial(Serial);
	delay(100);
	lcd.begin(16, 2);
	lcd.setCursor(0,0);

// ----
	lcd.clear();
	lcd.print(""SERVEUR "");
	lcd.print("+");
	lcd.print("myID");
	lcd.print("+");
	lcd.print("" : Démarrage..."");

	digitalWrite(13, 1-('1'-'1'));
	sdata[0] = 'm';
	sdata[1] = 's';
	sdata[2] = 'g';
	for(int i=3; i < 30; i++) {
		sdata[i] = ' ';
	}
	addr = XBeeAddress64(0x0, 0xFFFF);
	tx = Tx64Request(addr, sdata, sizeof(sdata));
	xbee.send(tx);
	lcd.clear();
	lcd.print(""Diffusion du signal de découverte..."");

}
void loop() {
	xbee.readPacket();
	if (xbee.getResponse().isAvailable()) {
	if (xbee.getResponse().getApiId() == RX_64_RESPONSE) {

	xbee.getResponse().getRx64Response(rx);
	rdata = rx.getData();
	String packet = "" ;
	for(int i=0; i<20; i++) {
		packet += (char) rdata[i];
	}

	if((-48 + (packet .charAt(0)))!= msg) {
// ----
// ----
	if((-48 + (type .charAt(0)))== "ALERTE") {
	digitalWrite(13, 1-('1'-'1'));
	lcd.clear();
	lcd.print(""URGENCE : "");
	lcd.print("+");
	lcd.print("packet");

	} 
 else {
	digitalWrite(13, 1-('1'-'0'));
	lcd.clear();
	lcd.print(""Info : "");
	lcd.print("+");
	lcd.print("packet");

}
}

}
}
}
