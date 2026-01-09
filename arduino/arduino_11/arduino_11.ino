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
	if((-48 + ((myID>=4) & (myID.charAt(0)))<=6)) {
target = 1;
}
	if((-48 + ((myID>=7) & (myID.charAt(0)))<=9)) {
target = 3;
}
	if((-48 + ((myID>=10) & (myID.charAt(0)))<=12)) {
target = 2;
}
}
void loop() {
	delay(100);
// ----
	if((-48 + (s .charAt(0)))== 1) {
	digitalWrite(13, 1-('1'-'1'));
	sdata[0] = 'm';
	sdata[1] = 's';
	sdata[2] = 'g';
	for(int i=3; i < 30; i++) {
		sdata[i] = ' ';
	}
	addr = XBeeAddress64(, );
	tx = Tx64Request(addr, sdata, sizeof(sdata));
	xbee.send(tx);
	lcd.clear();
	lcd.print(""DANGER GAZ ! Envoi au Sink "");
	lcd.print("+");
	lcd.print("target");

	delay(1000);
	} 
 else {
	digitalWrite(13, 1-('1'-'0'));
// ----
	if((-48 + (chance .charAt(0)))== 0) {
	sdata[0] = 'm';
	sdata[1] = 's';
	sdata[2] = 'g';
	for(int i=3; i < 30; i++) {
		sdata[i] = ' ';
	}
	addr = XBeeAddress64(, );
	tx = Tx64Request(addr, sdata, sizeof(sdata));
	xbee.send(tx);
	lcd.clear();
	lcd.print(""Ping routine..."");

}
	delay(1000);
}

}
