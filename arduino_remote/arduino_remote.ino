/*
 * Based on sources from http://pragprog.com/titles/msard/source_code
 *   Arduino_1_0/RemoteControl/InfraredProxy
 */

#include <EtherCard.h>
#include <IRremote.h>
#include <FiniteStateMachine.h>
#include <Timer.h>

#include "html_index_on.h"
#include "html_index_off.h"

#define ETHERNET_BUFFER_LENGTH 500

#define DEFAULT_STRIP_COLOR_CMD "61"

#define TIMER_DURATION 5*1000

const int ERROR_PIN = 4;
const int RELAY_PIN = 5;
const int PIR_PIN = 7;

#define MAX_PATH_LENGTH 128
char path[MAX_PATH_LENGTH];

PROGMEM prog_char repsonse_404[] = "HTTP/1.1 404 Not Found\nContent-Type: text/html\n\r\n<h1>ERROR!</h1><br>Ressource not found: ";

PROGMEM prog_char repsonse_data[] = "HTTP/1.1 200 OK\nConnection: close\n";

PROGMEM prog_char response_text_header[] = "HTTP/1.1 200 OK\nServer: arduino\nContent-Type: text/html\n\r\n";

PROGMEM prog_char response_favicon_header[] = "HTTP/1.1 200 OK\nServer: arduino\nContent-Length: 318\nContent-Type: image/x-icon\n\r\n";

PROGMEM prog_char response_favicon_content[] = {
             0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x10, 0x10, 0x10, 0x00, 0x01, 0x00, 0x04, 0x00, 0x28, 0x01, 0x00, 0x00, 0x16, 0x00,
             0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x01, 0x00, 0x04, 0x00, 0x00, 0x00,
             0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
             0x00, 0x00, 0x80, 0x80, 0x00, 0x00, 0x80, 0x80, 0x80, 0x00, 0xC0, 0xC0, 0xC0, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00,
             0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
             0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
             0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x44, 0x44, 0x41, 0x00, 0x00, 0x14, 0x44, 0x44, 0x44, 0x41, 0x00, 0x00, 0x00, 0x00,
             0x14, 0x44, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x44, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x40, 0x23,
             0x33, 0x20, 0x02, 0x33, 0x32, 0x04, 0x12, 0x30, 0x00, 0x32, 0x23, 0x00, 0x03, 0x21, 0x03, 0x00, 0x00, 0x03, 0x30, 0x03,
             0x00, 0x30, 0x03, 0x03, 0x33, 0x03, 0x30, 0x33, 0x30, 0x30, 0x03, 0x00, 0x00, 0x03, 0x30, 0x03, 0x00, 0x30, 0x02, 0x30,
             0x00, 0x32, 0x23, 0x00, 0x03, 0x20, 0x10, 0x23, 0x33, 0x20, 0x02, 0x33, 0x32, 0x01, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00,
             0x00, 0x04, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x44, 0x44, 0x41,
             0x00, 0x00, 0x00, 0x00, 0x14, 0x44, 0x44, 0x44, 0x41, 0x00, 0x00, 0x14, 0x44, 0x44, 0xF8, 0x1F, 0x00, 0x00, 0xE0, 0x07,
             0x00, 0x00, 0xC0, 0x03, 0x00, 0x00, 0x80, 0x01, 0x00, 0x00, 0x80, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
             0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x01,
             0x00, 0x00, 0x80, 0x01, 0x00, 0x00, 0xC0, 0x03, 0x00, 0x00, 0xE0, 0x07, 0x00, 0x00, 0xF8, 0x1F, 0x00, 0x00
             };

static byte mymac[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED };
static byte myip[] = { 10, 0, 0, 111 };

byte Ethernet::buffer[ETHERNET_BUFFER_LENGTH];

State StateOff = State(enterOff, updateOff, exitOff);
State StateAuto = State(enterAuto, updateAuto, exitAuto);
State StateManual = State(enterManual, updateManual, NULL);
 
FSM fsm = FSM(StateOff);     

Timer tmr;
int tmrEvent;

class InfraredProxy {
  IRsend _infrared_sender;
  
  public:
  void sendNEC32(char* ir_code) {
    long code = strtol(ir_code,NULL,16);
    long cmd = 0x00FF0000 | (code << 8) | (0x000000FF & ~code);
    _infrared_sender.sendNEC(cmd, 32);
  }
  
};

InfraredProxy ir_proxy;

/**
 * Checks if ethercard has received data and if the data are a GET request.
 * In case of a GET request the get path is copied into globale variable path.
 *
 **/
boolean hasWebRequest() {
  word len = ether.packetReceive();
  word pos = ether.packetLoop(len);
  
  if (pos) { // check if valid tcp data is received
    char* data = (char *) Ethernet::buffer + pos;
    if (strncmp("GET /", data, 5) == 0) {
      extractPath(data, path);
      return true;
    }
  } 
  return false;
}

/**
 * data - GET REQUEST 
 * path - extracted path from GET line, 
 *    e.g. "GET /favicon.ico HTTP/1.1" results in "/favicon.ico"
 *    
 **/
void extractPath(const char* data, char* path) {
  int i = 0;
  while(data[4+i] != ' ' && i < (MAX_PATH_LENGTH-1)) {
    path[i] = data[4+i];
    ++i;
  }
  path[i] = 0;  
}

void send_homepage_P(const char *content, int pagelen) {
  ether.httpServerReplyAck();

  memcpy_P(ether.tcpOffset(), response_text_header, sizeof response_text_header); 
  ether.httpServerReply_with_flags(sizeof response_text_header - 1, TCP_FLAGS_ACK_V);
  
  int idx = 0;
  int packetlen;
  while(idx < pagelen) {
    packetlen = min(ETHERNET_BUFFER_LENGTH-100, (pagelen - idx));
    memcpy_P(ether.tcpOffset(), &content[idx], packetlen); 
    idx += packetlen;
    
    if (idx != pagelen) {
      ether.httpServerReply_with_flags(packetlen, TCP_FLAGS_ACK_V);
    } else {
      ether.httpServerReply_with_flags(packetlen, TCP_FLAGS_ACK_V|TCP_FLAGS_FIN_V);
    }
  }
}

void send_favicon() {
  ether.httpServerReplyAck();
  
  memcpy_P(ether.tcpOffset(), response_favicon_header, sizeof response_favicon_header);
  ether.httpServerReply_with_flags(sizeof response_favicon_header - 1, TCP_FLAGS_ACK_V);
  
  memcpy_P(ether.tcpOffset(), response_favicon_content, sizeof response_favicon_content);
  ether.httpServerReply_with_flags(sizeof response_favicon_content, TCP_FLAGS_ACK_V|TCP_FLAGS_FIN_V);
}

void send_404(const char* path) {
  ether.httpServerReplyAck();
  
  memcpy_P(ether.tcpOffset(), repsonse_404, sizeof repsonse_404);
  ether.httpServerReply_with_flags(sizeof repsonse_404 - 1, TCP_FLAGS_ACK_V);

  memcpy(ether.tcpOffset(), path, sizeof path);
  ether.httpServerReply_with_flags(sizeof path - 1, TCP_FLAGS_ACK_V|TCP_FLAGS_FIN_V);
}

void handle_data_request() {
  ether.httpServerReplyAck();
  
  memcpy_P(ether.tcpOffset(), repsonse_data, sizeof repsonse_data);
  ether.httpServerReply_with_flags(sizeof repsonse_data - 1, TCP_FLAGS_ACK_V|TCP_FLAGS_FIN_V);
}

void handle_home_page_request() {
  if (fsm.isInState(StateOff)) {
    send_homepage_P(response_index_off_html_content, sizeof response_index_off_html_content - 1);
  } else {
    send_homepage_P(response_index_on_html_content, sizeof response_index_on_html_content - 1);
  }
}

void powerOff() {
  digitalWrite(RELAY_PIN, HIGH);
}

void powerOn() {
  digitalWrite(RELAY_PIN, LOW);
}

void stripOff() {
  ir_proxy.sendNEC32("41");
}

void stripOn() {
  ir_proxy.sendNEC32("c1");
}

void timerOn() {
  tmrEvent = tmr.after(TIMER_DURATION, timerTriggered);
}

void timerOff() {
  tmr.stop(tmrEvent);
}

void timerRestart() {
  tmr.stop(tmrEvent);
  tmrEvent = tmr.after(TIMER_DURATION, timerTriggered);
}

void enterStripDefaultMode() {
  ir_proxy.sendNEC32(DEFAULT_STRIP_COLOR_CMD);
}

void processWebEvent() {
  if (hasWebRequest()) {
    if (strcmp("/", path) == 0) {
      handle_home_page_request();
    } else if (strncmp("/ir/", path, 4) == 0) {
      if (fsm.isInState(StateManual)) {
        handleIrRequest();
      } else {
        fsm.transitionTo(StateManual);
      }
    } else if (strcmp("/on", path) == 0) {
      fsm.transitionTo(StateManual);
    } else if (strcmp("/off", path) == 0) {
      handle_data_request();
      fsm.transitionTo(StateOff);
    } else if (strcmp("/favicon.ico", path) == 0) {
      send_favicon();
    } else {
      send_404(path);
    }
  }
}

void processPirEvent() {
  if (!digitalRead(PIR_PIN)) {
    if (fsm.isInState(StateAuto)) {
      timerRestart();
    } else {
      fsm.transitionTo(StateAuto);
    }
  }
}

void handleIrRequest() {
  if (strncmp("/ir/", path, 4) == 0) {
    ir_proxy.sendNEC32(&path[4]);
  }
  handle_data_request();
}

// --------------------------------------------------------------------------------------------------
void enterOff() {
  stripOff();
  powerOff();
}

void updateOff() {
  processPirEvent();
  processWebEvent();
}

void exitOff() {
  powerOn();
  delay(200);
  stripOn();
  delay(50);
}

void enterAuto() {
  timerOn();
  enterStripDefaultMode();
}

void updateAuto() {
  processPirEvent();
  processWebEvent();
}

void exitAuto() {
  timerOff();
}

void enterManual() {
  handleIrRequest();
}

void updateManual() {
  processWebEvent();
}

// --------------------------------------------------------------------------------------------------
void timerTriggered() {
  fsm.transitionTo(StateOff);
}

// --------------------------------------------------------------------------------------------------
void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(ERROR_PIN, OUTPUT);
  
  if (ether.begin(sizeof Ethernet::buffer, mymac) == 0) {
    digitalWrite(ERROR_PIN, HIGH);
  } else {
    digitalWrite(ERROR_PIN, LOW);
  }  
  ether.staticSetup(myip);
}

void loop() {
  tmr.update();
  fsm.update();
}

