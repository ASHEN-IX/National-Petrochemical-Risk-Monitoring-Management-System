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

	delay(500);
// ----
	lcd.clear();
	lcd.print(""Gateway "");
	lcd.print("+");
	lcd.print("my_id");
	lcd.print("+");
	lcd.print("" Ready"");

next_hop = 0;
is_configured = 0;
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

	if((-48 + (packet .charAt(0)))== "") {
break;
}
// ----
	if((-48 + (prefix .charAt(0)))== "DISCOVERY") {
	if((-48 + (is_configured .charAt(0)))== 0) {
// ----
next_hop = sender_id;
is_configured = 1;
	digitalWrite(13, 1-('1'-'1'));
	lcd.clear();
	lcd.print(""Route OK vers "");
	lcd.print("+");
	lcd.print("next_hop");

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
}
	} 
 else {
	if((-48 + (is_configured .charAt(0)))== 1) {
	sdata[0] = 'f';
	sdata[1] = 'o';
	sdata[2] = 'r';
	sdata[3] = 'w';
	sdata[4] = 'a';
	sdata[5] = 'r';
	sdata[6] = 'd';
	sdata[7] = '_';
	sdata[8] = 'm';
	sdata[9] = 's';
	sdata[10] = 'g';
	for(int i=11; i < 30; i++) {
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
