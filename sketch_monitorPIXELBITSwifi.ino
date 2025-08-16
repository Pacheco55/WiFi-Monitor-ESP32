#include "esp_wifi.h"
#include "WiFi.h"

struct BeaconFrame {
  uint8_t type_subtype;
  uint8_t flags;
  uint16_t duration;
  uint8_t destination[6];
  uint8_t source[6];
  uint8_t bssid[6];
  uint16_t sequence;
  uint64_t timestamp;
  uint16_t interval;
  uint16_t capabilities;
} __attribute__((packed));

struct NetworkInfo {
  String essid;
  String bssid;
  String security;
  int channel;
  int rssi;
  unsigned long last_seen;
  int count;
};

NetworkInfo networks[20];
int net_count = 0;

bool show_essid = true, show_bssid = true, show_security = true, show_channel = true, show_rssi = true;
bool focused = false, menu_active = false;
String focus_essid = "", focus_bssid = "", focus_security = "";
int focus_channel = -1;

unsigned long last_report = 0;
unsigned long report_interval = 3000;
unsigned long total_packets = 0, filtered_packets = 0;

void showMenu() {
  Serial.println(F("\n<<< MONITOR WiFi PIXELBITS >>>"));
  Serial.println(F("\n     <<<por Pacheco 5 >>>"));
  Serial.print(F("Filtros: 1.ESSID")); Serial.print(show_essid ? F("[X]") : F("[ ]"));
  Serial.print(F(" 2.BSSID")); Serial.print(show_bssid ? F("[X]") : F("[ ]"));
  Serial.print(F(" 3.Seg")); Serial.print(show_security ? F("[X]") : F("[ ]"));
  Serial.print(F(" 4.Ch")); Serial.print(show_channel ? F("[X]") : F("[ ]"));
  Serial.print(F(" 5.RSSI")); Serial.println(show_rssi ? F("[X]") : F("[ ]"));
  
  Serial.print(F("Foco: e=ESSID b=BSSID s=Seg c=Canal x=Off"));
  if (focused) Serial.println(F(" [ACTIVO]"));
  else Serial.println();
  
  Serial.print(F("Config: t=Tiempo(")); Serial.print(report_interval); Serial.print(F("ms) l=Limpiar r=Reset"));
  Serial.println(F(" h=Menu m=Monitor"));
  
  Serial.print(F("Redes: ")); Serial.print(net_count);
  Serial.print(F(" Pkt: ")); Serial.print(total_packets);
  Serial.print(F(" Filt: ")); Serial.println(filtered_packets);
  Serial.print(F("Opcion: "));
}

String macToString(uint8_t* mac) {
  String result = "";
  for (int i = 0; i < 6; i++) {
    if (mac[i] < 16) result += "0";
    result += String(mac[i], HEX);
    if (i < 5) result += ":";
  }
  result.toUpperCase();
  return result;
}

String getSecurityType(uint16_t capabilities) {
  return (capabilities & 0x0010) ? F("ENC") : F("OPN");
}

String getESSID(uint8_t* payload, int len) {
  String essid = "";
  int pos = 36;
  
  while (pos < len - 2) {
    uint8_t id = payload[pos];
    uint8_t elen = payload[pos + 1];
    
    if (id == 0 && elen > 0 && elen < 33) {
      for (int i = 0; i < elen; i++) {
        if (payload[pos + 2 + i] >= 32 && payload[pos + 2 + i] <= 126) {
          essid += (char)payload[pos + 2 + i];
        }
      }
      break;
    }
    pos += 2 + elen;
  }
  
  return essid.length() ? essid : F("[HIDDEN]");
}

bool matchesFocus(String essid, String bssid, String security, int channel) {
  if (!focused) return true;
  if (focus_essid.length() && essid.indexOf(focus_essid) == -1) return false;
  if (focus_bssid.length() && bssid.indexOf(focus_bssid) == -1) return false;
  if (focus_security.length() && security != focus_security) return false;
  if (focus_channel != -1 && channel != focus_channel) return false;
  return true;
}

void addOrUpdateNetwork(String essid, String bssid, String security, int channel, int rssi) {
  for (int i = 0; i < net_count; i++) {
    if (networks[i].bssid == bssid) {
      networks[i].essid = essid;
      networks[i].security = security;
      networks[i].channel = channel;
      networks[i].rssi = rssi;
      networks[i].last_seen = millis();
      networks[i].count++;
      return;
    }
  }
  
  if (net_count < 20) {
    networks[net_count] = {essid, bssid, security, channel, rssi, millis(), 1};
    net_count++;
  }
}

void cleanOldNetworks() {
  unsigned long now = millis();
  int write_idx = 0;
  
  for (int read_idx = 0; read_idx < net_count; read_idx++) {
    if (now - networks[read_idx].last_seen < 30000) {
      if (write_idx != read_idx) {
        networks[write_idx] = networks[read_idx];
      }
      write_idx++;
    }
  }
  net_count = write_idx;
}

void sortByRSSI() {
  for (int i = 0; i < net_count - 1; i++) {
    for (int j = i + 1; j < net_count; j++) {
      if (networks[j].rssi > networks[i].rssi) {
        NetworkInfo temp = networks[i];
        networks[i] = networks[j];
        networks[j] = temp;
      }
    }
  }
}

void generateReport() {
  cleanOldNetworks();
  
  if (net_count == 0) {
    Serial.print(F("["));
    Serial.print(millis()/1000);
    Serial.println(F("s] Sin redes detectadas"));
    return;
  }
  
  sortByRSSI();
  
  Serial.print(F("\n--- REPORTE WiFi ")); 
  Serial.print(millis()/1000); 
  Serial.println(F("s ---"));
  Serial.print(F("Total:")); Serial.print(net_count);
  Serial.print(F(" Pkt:")); Serial.print(total_packets);
  Serial.print(F(" Filt:")); Serial.println(filtered_packets);
  
  for (int i = 0; i < net_count; i++) {
    bool is_focused = focused && matchesFocus(networks[i].essid, networks[i].bssid, 
                                              networks[i].security, networks[i].channel);
    
    Serial.print(is_focused ? F(">>> ") : F(""));
    Serial.print(i+1); Serial.print(F(". "));
    
    if (show_essid) {
      Serial.print(F("ESSID:")); 
      Serial.print(networks[i].essid); 
      Serial.print(F(" "));
    }
    if (show_bssid) {
      Serial.print(F("MAC:")); 
      Serial.print(networks[i].bssid); 
      Serial.print(F(" "));
    }
    if (show_security) {
      Serial.print(F("Sec:")); 
      Serial.print(networks[i].security); 
      Serial.print(F(" "));
    }
    if (show_channel) {
      Serial.print(F("Ch:")); 
      Serial.print(networks[i].channel); 
      Serial.print(F(" "));
    }
    if (show_rssi) {
      Serial.print(F("RSSI:")); 
      Serial.print(networks[i].rssi);
      if (networks[i].rssi > -50) Serial.print(F("(Ex)"));
      else if (networks[i].rssi > -70) Serial.print(F("(Good)"));
      else Serial.print(F("(Weak)"));
      Serial.print(F(" "));
    }
    Serial.print(F("x")); 
    Serial.println(networks[i].count);
  }
  
  Serial.println(F("========================"));
  filtered_packets = 0;
}

void promiscuous_rx_cb(void* buf, wifi_promiscuous_pkt_type_t type) {
  if (menu_active) return;
  
  wifi_promiscuous_pkt_t *pkt = (wifi_promiscuous_pkt_t*)buf;
  total_packets++;
  
  if (pkt->payload[0] == 0x80) {
    BeaconFrame* beacon = (BeaconFrame*)(pkt->payload);
    
    String bssid = macToString(beacon->bssid);
    String security = getSecurityType(beacon->capabilities);
    String essid = getESSID((uint8_t*)pkt->payload, pkt->rx_ctrl.sig_len);
    int channel = pkt->rx_ctrl.channel;
    int rssi = pkt->rx_ctrl.rssi;
    
    if (matchesFocus(essid, bssid, security, channel)) {
      filtered_packets++;
      addOrUpdateNetwork(essid, bssid, security, channel, rssi);
    }
  }
}

void handleInput() {
  if (!Serial.available()) return;
  
  String input = Serial.readStringUntil('\n');
  input.trim();
  input.toLowerCase();
  
  if (input == F("1")) {
    show_essid = !show_essid;
    Serial.print(F("ESSID ")); Serial.println(show_essid ? F("ON") : F("OFF"));
  }
  else if (input == F("2")) {
    show_bssid = !show_bssid;
    Serial.print(F("BSSID ")); Serial.println(show_bssid ? F("ON") : F("OFF"));
  }
  else if (input == F("3")) {
    show_security = !show_security;
    Serial.print(F("Seguridad ")); Serial.println(show_security ? F("ON") : F("OFF"));
  }
  else if (input == F("4")) {
    show_channel = !show_channel;
    Serial.print(F("Canal ")); Serial.println(show_channel ? F("ON") : F("OFF"));
  }
  else if (input == F("5")) {
    show_rssi = !show_rssi;
    Serial.print(F("RSSI ")); Serial.println(show_rssi ? F("ON") : F("OFF"));
  }
  else if (input == F("e")) {
    Serial.print(F("ESSID a seguir: "));
    while (!Serial.available()) delay(10);
    focus_essid = Serial.readStringUntil('\n');
    focus_essid.trim();
    focused = true;
    Serial.print(F("Siguiendo : ")); Serial.println(focus_essid);
  }
  else if (input == F("b")) {
    Serial.print(F("BSSID a seguir : "));
    while (!Serial.available()) delay(10);
    focus_bssid = Serial.readStringUntil('\n');
    focus_bssid.trim();
    focus_bssid.toUpperCase();
    focused = true;
    Serial.print(F("Siguiendo : ")); Serial.println(focus_bssid);
  }
  else if (input == F("s")) {
    Serial.print(F("Seguridad (ENC/OPN): "));
    while (!Serial.available()) delay(10);
    focus_security = Serial.readStringUntil('\n');
    focus_security.trim();
    focus_security.toUpperCase();
    focused = true;
    Serial.print(F("Siguiendo : ")); Serial.println(focus_security);
  }
  else if (input == F("c")) {
    Serial.print(F("Canal (1-13): "));
    while (!Serial.available()) delay(10);
    focus_channel = Serial.readStringUntil('\n').toInt();
    focused = true;
    Serial.print(F("Canal Siguiendo: ")); Serial.println(focus_channel);
  }
  else if (input == F("x")) {
    focused = false;
    focus_essid = focus_bssid = focus_security = "";
    focus_channel = -1;
    Serial.println(F("Seguir OFF"));
  }
  else if (input == F("t")) {
    Serial.print(F("Intervalo (100-60000ms): "));
    while (!Serial.available()) delay(10);
    unsigned long new_interval = Serial.readStringUntil('\n').toInt();
    if (new_interval >= 100 && new_interval <= 60000) {
      report_interval = new_interval;
      Serial.print(F("Set to: ")); Serial.println(report_interval);
      last_report = millis();
    } else {
      Serial.println(F("Rango Invalido"));
    }
  }
  else if (input == F("l")) {
    net_count = 0;
    total_packets = filtered_packets = 0;
    Serial.println(F("Limpio"));
  }
  else if (input == F("r")) {
    show_essid = show_bssid = show_security = show_channel = show_rssi = true;
    focused = false;
    focus_essid = focus_bssid = focus_security = "";
    focus_channel = -1;
    net_count = 0;
    total_packets = filtered_packets = 0;
    report_interval = 3000;
    Serial.println(F("Reset completo"));
  }
  else if (input == F("h")) {
    showMenu();
    return;
  }
  else if (input == F("m")) {
    menu_active = false;
    Serial.println(F("Monitoring..."));
    last_report = millis();
    return;
  }
  
  delay(200);
  showMenu();
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println(F("=== WiFi Monitor ESP32 ==="));
  Serial.println(F("PIXELBITS Studios 2025"));
  Serial.println(F("por Pacheco 55"));
  
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);
  
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_promiscuous_rx_cb(promiscuous_rx_cb);
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
  
  Serial.println(F("Features:"));
  Serial.println(F("- Auto scan a canales 1-13"));
  Serial.println(F("- Informacion completa de la red"));
  Serial.println(F("- Filtros avanzados"));
  Serial.println(F("- Modo seguimiento"));
  Serial.println(F("- Intervalos configurables"));
  
  Serial.println(F("\nMonitor iniciado - ENTER para menu"));
  last_report = millis();
}

void loop() {
  if (Serial.available() && !menu_active) {
    String input = Serial.readStringUntil('\n');
    menu_active = true;
    showMenu();
  }
  
  if (menu_active) {
    handleInput();
  }
  
  if (!menu_active && millis() - last_report >= report_interval) {
    generateReport();
    last_report = millis();
  }
  
  static unsigned long lastChannelChange = 0;
  static int currentChannel = 1;
  
  if (!menu_active && millis() - lastChannelChange > 2000) {
    if (focus_channel == -1) {
      currentChannel = (currentChannel % 13) + 1;
      esp_wifi_set_channel(currentChannel, WIFI_SECOND_CHAN_NONE);
    }
    lastChannelChange = millis();
  }
  
  delay(10);
}