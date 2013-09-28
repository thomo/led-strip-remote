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
#include "html_config.h"

#define ETHERNET_BUFFER_LENGTH 500

char auto_color[3] = "61";

int timeout = 15; 

const int ERROR_PIN = 4;
const int RELAY_PIN = 5;
const int PIR_PIN = 7;

#define MAX_PATH_LENGTH 20
char path[MAX_PATH_LENGTH+1];

#define MAX_PARAMS_LENGTH 20
char params[MAX_PARAMS_LENGTH+1];

#define MAX_LINE_LENGTH 200
char line[MAX_LINE_LENGTH+1];

char* netdata;

PROGMEM prog_char response_404[] = "HTTP/1.1 404 Not Found\nContent-Type: text/html\n\r\n<h1>ERROR!</h1><br>Ressource not found: ";

PROGMEM prog_char response_data[] = "HTTP/1.1 200 OK\nConnection: close\n";

PROGMEM prog_char response_post_mode_with_redirect[] = "HTTP/1.1 303 OK\nLocation: /\n";

PROGMEM prog_char response_post_config[] = "HTTP/1.1 200 OK\nConnection: close\nContent-Type: text/html;charset=utf-8\nContent-Length: 7\n\r\nStored!\r\n";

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
      extractParams(netdata, params, MAX_PARAMS_LENGTH);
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

/**
 * Extract a line from source and put content into line buffer. 
 * Return: number of consumed characters in source
 **/
int extractLine(const char* source) {
  int i = 0;
  int j = 0;
  while(source[i] != '\n' && source[i] != 0 && i < MAX_LINE_LENGTH) {
    if (source[i] != '\r') {
      line[j] = source[i];
      ++j;
    } 
    ++i;
  }
  line[j] = 0;  
  return i;
}

int searchEmptyLine(const char* source) {
  int idx = 0;
  while(idx < strlen(source)) {
    idx += (extractLine(&source[idx]) + 1);

    if (strlen(line) == 0) {
      return idx;
    }
  }
  
  return -1;
}

void extractParams(const char* source, char* target, int targetsize) {
  int startIdx = searchEmptyLine(source);
  
  if (startIdx > 0) {
    extractLine(&source[startIdx]);
    strncpy(target, line, targetsize);
  } else {
    target[0] = 0;  
  }  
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

void sendWebpage_P(const char *content, int pagelen) {
  sendHeaderReply_P(response_text_header, sizeof response_text_header, TCP_FLAGS_ACK_V);
  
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
    sendWebpage_P(response_index_off_html_content, sizeof response_index_off_html_content - 1);
  } else {
    sendWebpage_P(response_index_on_html_content, sizeof response_index_on_html_content - 1);
  }
}

// --------------------------------------------------------------------------------------------

void postConfigResponse() {
  sendHeaderReply_P(response_post_config, sizeof response_post_config, TCP_FLAGS_ACK_V|TCP_FLAGS_FIN_V);
}

void handleConfigPost() {
  if (strncmp("timeout=", params, 8) == 0) {
    timeout = strtol(&params[8],NULL,10);
    postConfigResponse();
  } else if (strncmp("color=", params, 6) == 0) {
    strncpy(auto_color, &params[6], 2);
    postConfigResponse();
  } else {
    handleDataRequest();
  }
 }

void handleModePost() {
  if (strcmp("state=on", params) == 0) {
    fsm.transitionTo(StateManual);
    sendHeaderReply_P(response_post_mode_with_redirect, sizeof response_post_mode_with_redirect, TCP_FLAGS_ACK_V|TCP_FLAGS_FIN_V);
  } else if (strcmp("state=off", params) == 0) {
    fsm.transitionTo(StateOff);
    sendHeaderReply_P(response_post_mode_with_redirect, sizeof response_post_mode_with_redirect, TCP_FLAGS_ACK_V|TCP_FLAGS_FIN_V);
  } else if (strncmp("color=", params, 6) == 0) {
    ir_proxy.sendNEC32(&params[6]);  
    handleDataRequest();
  } else {
    handleDataRequest();
  }
}

// --------------------------------------------------------------------------------------------

void processWebEvent() {
  if (hasWebRequest()) {
    if (hasGetRequest()) {
      if (strcmp("/", path) == 0) {
        handleHomePageRequest();
      } else if (strcmp("/config", path) == 0) {
        sendWebpage_P(response_config_html_content, sizeof response_config_html_content - 1);
      } else if (strcmp("/favicon.ico", path) == 0) {
        sendFavicon();
      } else {
        send404(path);
      }
    } 
    else if (hasPostRequest()) {
      if (strcmp("/mode", path) == 0) {
        if (fsm.isInState(StateManual)) {
          handleModePost();
        } else {
          fsm.transitionTo(StateManual);
        }
      } else if (strcmp("/config", path) == 0) {
        handleConfigPost();
      } else {
        send404(path);
      }
    }
  }
}

void processPirEvent() {
  if (digitalRead(PIR_PIN)) {
    if (fsm.isInState(StateAuto)) {
      timerRestart();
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

void timerTriggered() {
  fsm.transitionTo(StateOff);
}

void timerOn() {
  tmrEvent = tmr.after(timeout * 1000, timerTriggered);
}

void timerOff() {
  tmr.stop(tmrEvent);
}

void timerRestart() {
  enterStripDefaultMode();
  tmr.stop(tmrEvent);
  timerOn();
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
  delay(1000);
  stripOn();
  delay(50);
}

// +++++++++++++++++++++++++++++++++++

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

// +++++++++++++++++++++++++++++++++++

void enterManual() {
  handleModePost();
}

void updateManual() {
  processWebEvent();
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

