
/*
 * Based on sources from http://pragprog.com/titles/msard/source_code
 *   Arduino_1_0/RemoteControl/InfraredProxy
 */

#include <EtherCard.h>
#include <IRremote.h>

#include "index_html.h"

#define IS_EQUAL(a,b) !strcasecmp(a,b)

#define ETHERNET_BUFFER_LENGTH 500

#define MAX_PATH_LENGTH 128
char path[MAX_PATH_LENGTH];

#define IR_CMD_OFF 16728510 
int power_pin = 7;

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

             
/*
class InfraredProxy {
  IRsend _infrared_sender;

  // Get characters from client and stores them into buffer until a '\n' is found 
  // (or buffer_length is reached or no further chars are available)
  void read_line(char* buffer, const int buffer_length) {
    int buffer_pos = 0;
    while (client.available() && (buffer_pos < buffer_length - 1)) {
      const char c = client.read();
      if (c == '\n')
        break;
      if (c != '\r')
        buffer[buffer_pos++] = c;
    }
    buffer[buffer_pos] = '\0';
  }

  void process_raw_data(long value) {
    if (value == 0) {
      digitalWrite(power_pin, HIGH);
      _infrared_sender.sendNEC(IR_CMD_OFF, 32);
    } else {
      digitalWrite(power_pin, LOW);
    }
  }

  bool process_command_data(const char* protocol, const int bits, const long value) {
    bool result = true;
    if (!strcasecmp(protocol, "NEC"))
      _infrared_sender.sendNEC(value, bits);
    else if (!strcasecmp(protocol, "SONY"))
      _infrared_sender.sendSony(value, bits);
    else if (!strcasecmp(protocol, "RC5"))
      _infrared_sender.sendRC5(value, bits);
    else if (!strcasecmp(protocol, "RC6"))
      _infrared_sender.sendRC6(value, bits);
    else if (!strcasecmp(protocol, "RAW"))
      process_raw_data(value);
    else
      result = false;
    return result;
  }
  
  bool is_index_request(char* path) {
    return strlen(path) == 0 || IS_EQUAL(path,"/") || IS_EQUAL(path,"/index.html");
  }
  
  void handle_command_request(EthernetClient client, char* path) {
      char* args[3];
      for (char** ap = args; (*ap = strsep(&path, "/")) != NULL;)
        if (**ap != '\0')
          if (++ap >= &args[3])
            break;
      const int  bits = atoi(args[1]);
      const long value = atol(args[2]);    
      if (process_command_data(args[0], bits, value)) {
        client.println("HTTP/1.1 200 OK\nConnection: close\n");
      } else {
        client.println("HTTP/1.1 400 Bad Request\nConnection: close\n");
      }
  }
  
  void handle_request(EthernetClient client, char* path) {
 
    if (is_index_request(path)) {
      handle_index_request(client, path);
    } else {
      handle_command_request(client, path);
    }
  }
  
  bool is_empty_line(char* line) {
    return !strcmp(line, "");
  }
  
  public:
  
  // handle requests
  void receive_from_server(EthernetServer server) {
    const int MAX_LINE = 256;
    
    char line[MAX_LINE];
    char cmd_line[MAX_LINE];
    cmd_line[0] = '\0';
    
    EthernetClient client = server.available();
    if (client) {
      while (client.connected()) {
        if (client.available()) {
          read_line(client, line, MAX_LINE);
          
          // check for GET request
          if (line[0] == 'G' && line[1] == 'E' && line[2] == 'T') {
            char* sub = line;
            strsep(&sub, " ");                                        // remove request method (GET )
            strncpy(cmd_line, strsep(&sub, " "), MAX_LINE);           // copy path to cmd_line
            cmd_line[MAX_LINE - 1] = '\0';
          }
          // send response after processing all request lines 
          else if (is_empty_line(line)) {
            handle_request(client, cmd_line);
            break;
          } // else ignore any other line
        }
      }
      delay(1);
      client.stop();
    }
  }  
};

const unsigned int PROXY_PORT = 80;
const unsigned int BAUD_RATE = 9600;

InfraredProxy ir_proxy;
*/

boolean isGetRequest(const char* data) {
  return strncmp("GET /", data, 5) == 0;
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
  path[i] = '\0';  
  
  Serial.println(path);
}

void send_homepage() {
  ether.httpServerReplyAck();

  memcpy_P(ether.tcpOffset(), response_text_header, sizeof response_text_header); 
  ether.httpServerReply_with_flags(sizeof response_text_header - 1, TCP_FLAGS_ACK_V);
  
  int pagelen = sizeof response_index_html_content - 1;

  int idx = 0;
  int packetlen;
  while(idx < pagelen) {
    packetlen = min(ETHERNET_BUFFER_LENGTH-100, (pagelen - idx));
    memcpy_P(ether.tcpOffset(), &response_index_html_content[idx], packetlen); 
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

static byte mymac[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED };
static byte myip[] = { 10, 0, 0, 111 };

byte Ethernet::buffer[ETHERNET_BUFFER_LENGTH];

void setup() {
  Serial.begin(57600);

//  pinMode(power_pin, OUTPUT);
  
  if (ether.begin(sizeof Ethernet::buffer, mymac) == 0) {
    Serial.println( "ERROR: Failed to access Ethernet controller");
  } else {
    Serial.println( "Successful access Ethernet controller");
  }  

  ether.staticSetup(myip);
}

void loop() {
  word len = ether.packetReceive();
  word pos = ether.packetLoop(len);
  
  if (pos) { // check if valid tcp data is received
    char* data = (char *) Ethernet::buffer + pos;
    
    if (isGetRequest(data)) {
      extractPath(data, path);
      if (strcmp("/", path) == 0) {
        send_homepage();
      } else if (strcmp("/favicon.ico", path) == 0) {
        send_favicon();
      }
    } else {
      // no get - ignore
    }
    
  }
}
