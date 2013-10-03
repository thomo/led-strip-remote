/*
 * Based on sources from http://pragprog.com/titles/msard/source_code
 *   Arduino_1_0/RemoteControl/InfraredProxy
 */

#include <EtherCard.h>
#include <IRremote.h>
#include <FiniteStateMachine.h>
#include <Timer.h>

#include "res_index_on.h"
#include "res_index_off.h"
#include "res_config.h"
#include "res_css.h"
#include "res_js.h"

#define ETHERNET_BUFFER_LENGTH 200
byte Ethernet::buffer[ETHERNET_BUFFER_LENGTH];
char* netdata;

const int ERROR_PIN = 4;
const int RELAY_PIN = 5;
const int PIR_PIN = 7;

#define MAX_PATH_LENGTH 200
char path[MAX_PATH_LENGTH+1];

PROGMEM prog_char response_404[] = "HTTP/1.1 404 Not Found\nConnection: close\nContent-Type: text/html\n\r\n<h1>ERROR!</h1><br>Ressource not found: ";

PROGMEM prog_char response_data[] = "HTTP/1.1 200 OK\nConnection: close\n";

PROGMEM prog_char response_post_mode_with_redirect[] = "HTTP/1.1 303 OK\nLocation: /\n";

PROGMEM prog_char response_post_config[] = "HTTP/1.1 200 OK\nConnection: close\nContent-Type: text/html;charset=utf-8\nContent-Length: 7\n\r\nStored!\r\n";

PROGMEM prog_char response_favicon_header[] = "HTTP/1.1 200 OK\nConnection: close\nContent-Length: 318\nContent-Type: image/x-icon\n\r\n";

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
static byte myip[] = { 10, 0, 0, 252 };

// runtime configuration 
char auto_color[3] = "61";
unsigned long auto_timeout_sec = 15; 
unsigned long manual_timeout_hours = 4;

// --------------------------------------------------------------------------------------------------

State StateOff = State(enterOff, updateOff, exitOff);
State StateAuto = State(enterAuto, updateAuto, exitAuto);
State StateManual = State(enterManual, updateManual, NULL);
 
FSM fsm = FSM(StateOff);     

// --------------------------------------------------------------------------------------------------

Timer tmr;
int tmrEvent;

void timerTriggered() {
  fsm.transitionTo(StateOff);
}

void timerOn(unsigned long period) {
  tmrEvent = tmr.after(period, timerTriggered);
}

void timerOnAuto() {
  timerOn(auto_timeout_sec * 1000);
}

void timerOnManual() {
  timerOn(manual_timeout_hours * 1000 * 60 * 60);
}

void timerOff() {
  tmr.stop(tmrEvent);
}

void timerRestartAuto() {
  tmr.stop(tmrEvent);
  timerOnAuto();
}

void timerRestartManual() {
  tmr.stop(tmrEvent);
  timerOnManual();
}

// --------------------------------------------------------------------------------------------------

class InfraredProxy {
  IRsend _infrared_sender;
  
  public:
  void sendNEC32(const char* ir_code) {
    long code = strtol(ir_code,NULL,16);
    long cmd = 0x00FF0000 | (code << 8) | (0x000000FF & ~code);
    _infrared_sender.sendNEC(cmd, 32);
  }
  
};

InfraredProxy ir_proxy;

// --------------------------------------------------------------------------------------------------

/**
 * Checks if ethercard has received data.
 *
 **/
boolean hasWebRequest() {
  word len = ether.packetReceive();
  word pos = ether.packetLoop(len);
  
  if (pos) { // check if valid tcp data is received
    netdata = (char *) Ethernet::buffer + pos;
    return true;
  }
  return false;
}

/**
 * Check if data are a GET request.
 * In case of a GET request the get path is copied into globale variable path
 */
boolean hasGetRequest() {
  if (strncmp("GET /", netdata, 5) == 0) {
      extractPath(netdata, 4);
      return true;
  } 
  return false;
}

boolean hasPostRequest() {
  if (strncmp("POST /", netdata, 5) == 0) {
      extractPath(netdata, 5);
      return true;
  } 
  return false;
}

/**
 * data - REQUEST Header
 * path - extracted path from first line (GET/POST line), 
 *    e.g. "GET /favicon.ico HTTP/1.1" results in "/favicon.ico"
 *    
 **/
void extractPath(const char* source, int startIdx) {
  int i = 0;
  while(source[startIdx+i] != ' ' && i < MAX_PATH_LENGTH) {
    path[i] = source[startIdx+i];
    ++i;
  }
  path[i] = 0;  
}

// --------------------------------------------------------------------------------------------

void sendHeaderReply_P(const char *header_content, int header_content_len, int flags) {
  ether.httpServerReplyAck();

  memcpy_P(ether.tcpOffset(), header_content, header_content_len); 
  ether.httpServerReply_with_flags(header_content_len - 1, flags);
}

void handleDataRequest() {
  sendHeaderReply_P(response_data, sizeof response_data, TCP_FLAGS_ACK_V|TCP_FLAGS_FIN_V);
}

// --------------------------------------------------------------------------------------------

void sendWebpage_P(const char *content, int pagelen, char* contentType) {
  ether.httpServerReplyAck();

  char header[80];
  sprintf(header, "HTTP/1.1 200 OK\nServer: arduino\nContent-Type: %s\n\r\n", contentType);

  memcpy(ether.tcpOffset(), header, strlen(header)); 
  ether.httpServerReply_with_flags(strlen(header), TCP_FLAGS_ACK_V);
  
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

void sendFavicon() {
  sendHeaderReply_P(response_favicon_header, sizeof response_favicon_header, TCP_FLAGS_ACK_V);
  
  memcpy_P(ether.tcpOffset(), response_favicon_content, sizeof response_favicon_content);
  ether.httpServerReply_with_flags(sizeof response_favicon_content, TCP_FLAGS_ACK_V|TCP_FLAGS_FIN_V);
}

void send404(const char* path) {
  sendHeaderReply_P(response_404, sizeof response_404, TCP_FLAGS_ACK_V);

  memcpy(ether.tcpOffset(), path, sizeof path);
  ether.httpServerReply_with_flags(sizeof path - 1, TCP_FLAGS_ACK_V|TCP_FLAGS_FIN_V);
}

void handleHomePageRequest() {
  if (fsm.isInState(StateOff)) {
    sendWebpage_P(response_index_off_html_content, sizeof response_index_off_html_content - 1, "text/html");
  } else {
    sendWebpage_P(response_index_on_html_content, sizeof response_index_on_html_content - 1, "text/html");
  }
}

// --------------------------------------------------------------------------------------------

void postConfigResponse() {
  sendHeaderReply_P(response_post_config, sizeof response_post_config, TCP_FLAGS_ACK_V|TCP_FLAGS_FIN_V);
}

void handleConfigPost(const char* params) {
  if (strncmp("ato=", params, 4) == 0) {
    auto_timeout_sec = strtol(&params[4],NULL,10);
    postConfigResponse();
  } else if (strncmp("mto=", params, 4) == 0) {
    manual_timeout_hours = strtol(&params[4],NULL,10);
    postConfigResponse();
  } else if (strncmp("color=", params, 6) == 0) {
    strncpy(auto_color, &params[6], 2);
    postConfigResponse();
  } else {
    handleDataRequest();
  }
 }

void handleStatePost(const char* params) {
  if (strcmp("on", params) == 0) {
    fsm.transitionTo(StateManual);
    sendHeaderReply_P(response_post_mode_with_redirect, sizeof response_post_mode_with_redirect, TCP_FLAGS_ACK_V|TCP_FLAGS_FIN_V);
  } else if (strcmp("off", params) == 0) {
    fsm.transitionTo(StateOff);
    sendHeaderReply_P(response_post_mode_with_redirect, sizeof response_post_mode_with_redirect, TCP_FLAGS_ACK_V|TCP_FLAGS_FIN_V);
  } else {
    handleDataRequest();
  }
}

void handleIrCodePost(const char* params) {
  if (!fsm.isInState(StateOff)) {
    ir_proxy.sendNEC32(params);
    timerRestartManual();
  }  
  handleDataRequest();
}

void handlePostRequest() {
  if (strncmp("/state?", path, 7) == 0) {
    handleStatePost(&path[7]);
  } else if (strncmp("/ir?", path, 4) == 0) {
    handleIrCodePost(&path[4]);
  } else if (strncmp("/config?", path, 8) == 0) {
    handleConfigPost(&path[8]);
  } else {
    send404(path);
  }
}
// --------------------------------------------------------------------------------------------

void processWebEvent() {
  if (hasWebRequest()) {
    if (hasGetRequest()) {
      if (strcmp("/", path) == 0) {
        handleHomePageRequest();
      } else if (strcmp("/config", path) == 0) {
        sendWebpage_P(response_config_html_content, sizeof response_config_html_content - 1, "text/html");
      } else if (strcmp("/my.css", path) == 0) {
        sendWebpage_P(response_my_css_content, sizeof response_my_css_content - 1, "text/css");
      } else if (strcmp("/my.js", path) == 0) {
        sendWebpage_P(response_my_js_content, sizeof response_my_js_content - 1, "text/javascript");
      } else if (strcmp("/favicon.ico", path) == 0) {
        sendFavicon();
      } else {
        send404(path);
      }
    } 
    else if (hasPostRequest()) {
      handlePostRequest();
    }
  }
}

void processPirEvent() {
  if (digitalRead(PIR_PIN)) {
    if (fsm.isInState(StateAuto)) {
      enterStripDefaultMode();
      timerRestartAuto();
    } else {
      fsm.transitionTo(StateAuto);
    }
  }
}

// --------------------------------------------------------------------------------------------------

void enterStripDefaultMode() {
  ir_proxy.sendNEC32(auto_color);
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
  delay(1000);  // to ensure power adapter is switched on and operate in a solid way
  stripOn();
  delay(50);
}

// +++++++++++++++++++++++++++++++++++

void enterAuto() {
  timerOnAuto();
  enterStripDefaultMode();
}

void updateAuto() {
  processPirEvent();
  processWebEvent();
}

void exitAuto() {
  timerOff();
}

// +++++++++++++++++++++++++++++++++++

void enterManual() {
  timerOnManual();
  handlePostRequest();
}

void updateManual() {
  processWebEvent();
}

// --------------------------------------------------------------------------------------------------
void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(ERROR_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);
  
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
 
