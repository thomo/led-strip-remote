LED Strip with Web Interface
============================

I want to control a LED RGB strip by a web interface. My setup:
- Arduino (clone) with Ethernet shield to receive the commands
- led strip controller to control the rgb strip

I want to use the led controller to control the rgb strip because in this case I don't have to deal with PWM programming (to output the right color).

This means the Arduino has to send the ir codes to the led controller.

Web interface
-------------

The web interface is a small web page with some embedded javascript code. The javascript code is used to send the GET requests to the Arduino without leave the web page.

![<img height="200px" src="http://hg.handverdrahtet.org/led-strip-remote/raw/default/images/website_remote.png">](http://hg.handverdrahtet.org/led-strip-remote/raw/default/images/website_remote.png)

Circuit to connect Arduino with LED strip controller
----------------------------------------------------

I connect the Arduino with the strip controller by using a opto-coupler (MB111 - from GDR).

![<img height="200px" src="http://hg.handverdrahtet.org/led-strip-remote/raw/default/images/circuit_stripdriver.jpg">](http://hg.handverdrahtet.org/led-strip-remote/raw/default/images/circuit_stripdriver.jpg)

Arduino Pro Mini Clone
----------------------
additional hardware modules

* ENC28J60 Ethernet Module
* Relais Module - to switch on/off LED strip power supply
* 2x PIR modules

Connection Arduino Pro Mini to xxxENC28J60

* Pin 5V - VCC ENC28J60
* Pin GND - GND ENC28J60
* Pin 13 - SCK ENC28J60
* Pin 12 - MISO ENC28J60
* Pin 11 - MOSI ENC28J60
* Pin 8 - CS ENC28J60

* Pin 3 - IR Strip Output
* Pin 4 - Error LED
* Pin 5 - Relay Output
* Pin 7 - PIR Input


Used 3rd party libraries
------------------------
* [IRRemote](https://github.com/shirriff/Arduino-IRremote) - downloaded 2013-07-06 
* [EtherCard](https://github.com/jcw/ethercard) - downloaded 2013-09-08 
* [FinalStateMachine](http://playground.arduino.cc/Code/FiniteStateMachine) - downloaded 2013-09-15 from [here](http://arduino-info.wikispaces.com/HAL-LibrariesUpdates)
* [Timer](http://playground.arduino.cc/Code/Timer) - downloaded 2013-09-15 from [github](https://github.com/JChristensen/Timer)

Proof of Concept - Arduino Uno with Ethernet Shield
---------------------------------------------------
Controlling a LED strip controller (LED-SF-00297, bought 2012, Aldi Nord, Germany) using an Arduino Uno with Ethernet shield.

![<img height="200px" src="http://hg.handverdrahtet.org/led-strip-remote/raw/default/images/arduino_ethernetshield_driver_led_strip_controller.jpg">](http://hg.handverdrahtet.org/led-strip-remote/raw/default/images/arduino_ethernetshield_driver_led_strip_controller.jpg)

The corresponding code is in the subfolder arduino_remote. If you use the Uno based version you have to use the [code tagged 'uno_w_netshield'](http://hg.handverdrahtet.org/led-strip-remote/commits/tag/uno_w_netshield) 

Content
=======

+ arduino_remote - remote control using an Arduino Uno with Ethernet shield
+ wattuino_remote - remote control using an Wattuino with ENC28J60 module
+ ir_decode - small arduino project to read out ir codes from ir controller 
+ libs - used 3rd party libraries
