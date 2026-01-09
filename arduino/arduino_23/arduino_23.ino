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
next_hop = 0;
is_configured = 0;
is_transmitting = 0;
	lcd.clear();
	lcd.print(""Relais "");
	lcd.print("+");
	lcd.print("myID");
	lcd.print("+");
	lcd.print("" en attente..."");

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

	if((-48 + (is_configured .charAt(0)))== 0) {
// ----
	if((-48 + (prefix .charAt(0)))== "DISCOVERY") {
// ----
next_hop = sender_id;
is_configured = 1;
	digitalWrite(13, 1-('1'-'1'));
	delay(100);
	sdata[0] = 'm';
	sdata[1] = 'y';
	sdata[2] = '_';
	sdata[3] = 'm';
	sdata[4] = 's';
	sdata[5] = 'g';
	for(int i=6; i < 30; i++) {
		sdata[i] = ' ';
	}
	addr = XBeeAddress64(0x0, 0xFFFF);
	tx = Tx64Request(addr, sdata, sizeof(sdata));
	xbee.send(tx);
	lcd.clear();
	lcd.print(""Connecté ! Relais vers : "");
	lcd.print("+");
	lcd.print("next_hop");

}
	} 
 else {
// ----
	if((-48 + (prefix .charAt(0)))!= "DISCOVERY") {
	sdata[0] = 'p';
	sdata[1] = 'a';
	sdata[2] = 'c';
	sdata[3] = 'k';
	sdata[4] = 'e';
	sdata[5] = 't';
	for(int i=6; i < 30; i++) {
		sdata[i] = ' ';
	}
	addr = XBeeAddress64(, );
	tx = Tx64Request(addr, sdata, sizeof(sdata));
	xbee.send(tx);
	delay(50);
}
}

}
}
}
