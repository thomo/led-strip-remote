LED Strip with Web Interface
============================

I want to control a LED RGB strip by a web interface. My setup:
- Arduino (clone) with Ethernet shield to receive the commands
- led strip controller to control the rgb strip

I want to use the led controller to control the rgb strip because in this case I don't have to deal with PWM programming (to output the right color).

This means the Arduino has to send the ir codes to the controller.

Web interface
-------------

The web interface is a small web page with some embedded javascript code. The javascript code is used to send the GET requests to the Arduino without leave the web page.

![<img height="200px" src="http://hg.handverdrahtet.org/led-strip-remote/raw/default/images/website_remote.png">](http://hg.handverdrahtet.org/led-strip-remote/raw/default/images/website_remote.png)

Circuit to connect Arduino with LED strip controller
----------------------------------------------------

I connect the Arduino with the strip controller by using a opto-coupler (MB111 - from GDR).

![<img height="200px" src="http://hg.handverdrahtet.org/led-strip-remote/raw/default/images/circuit_stripdriver.jpg">](http://hg.handverdrahtet.org/led-strip-remote/raw/default/images/circuit_stripdriver.jpg)

Arduino Uno with Ethernet Shield
--------------------------------
Controlling a LED strip controller (LED-SF-00297, bought 2012, Aldi Nord, Germany) using an Arduino Uno with Ethernet shield.

![<img height="200px" src="http://hg.handverdrahtet.org/led-strip-remote/raw/default/images/arduino_ethernetshield_driver_led_strip_controller.jpg">](http://hg.handverdrahtet.org/led-strip-remote/raw/default/images/arduino_ethernetshield_driver_led_strip_controller.jpg)

The corresponding code is in the subfolder arduino_remote.

Content
=======

+ arduino_remote - remote control using an Arduino Uno with Ethernet shield
+ wattuino_remote - remote control using an Wattuino with 
+ ir_decode - small arduino project to read out ir codes from ir controller 
