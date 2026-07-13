#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"
const int ledPin = 2;
const char* SSID = SECRET_SSID;
const char* PASSWORD = SECRET_PASSWORD;

WebServer server(80);
int blinkDelay = 1000; 
String wifiListHTML = ""; 
String page() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <title>ESP32 Dashboard</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
        body { 
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; 
            text-align: center; 
            background: #f1f5f9; /* Premium soft cool-grey background */
            margin: 0; 
            padding: 20px;
            color: #333333; 
        }
        h1 { 
            color: #0056b3; 
            margin-bottom: 30px;
            font-weight: 600;
        }
        .container {
            display: flex;
            flex-direction: row;
            justify-content: center;
            align-items: flex-start;
            gap: 25px;
            max-width: 900px;
            margin: 0 auto;
            flex-wrap: wrap;
        }
        .card { 
            background: #fafbfc; /* Elegant off-white/cream card backgrounds */
            padding: 24px; 
            flex: 1;
            min-width: 320px;
            max-width: 400px;
            border-radius: 16px; 
            box-sizing: border-box;
        }
        .card.scanner-card {
            border: 3px solid #28a745; /* Clean Green Border */
        }
        .card.delay-card {
            border: 3px solid #007bff; /* Premium Blue Border */
        }
        h2 { 
            margin-top: 0;
            font-size: 20px;
            margin-bottom: 18px;
            font-weight: 600;
        }
        .scanner-card h2 { color: #28a745; } 
        .delay-card h2 { color: #007bff; }   
        
        .btn-green {
            display: inline-block;
            background-color: #28a745; 
            color: white;
            padding: 12px 20px;
            text-decoration: none;
            border-radius: 8px;
            font-weight: bold;
            transition: background-color 0.2s ease;
            border: none;
            cursor: pointer;
            font-size: 15px;
            width: 100%;
            box-sizing: border-box;
        }
        .btn-green:hover { 
            background-color: #1e7e34;
        }
        
        ul { list-style: none; text-align: left; padding: 0; margin-top: 20px; }
        li { 
            padding: 12px 14px; 
            background: #f1f5f9; /* Matches background canvas for clean cutouts */
            margin-bottom: 8px; 
            border-radius: 8px;
            border-left: 4px solid #28a745; 
            font-size: 14px;
        }
        
        .delay-display {
            font-size: 16px;
            margin-bottom: 20px;
            background: #e7f1ff; 
            padding: 12px;
            border-radius: 8px;
            border-left: 4px solid #007bff;
            text-align: left;
        }
        .delay-display b { color: #007bff; }
        
        input[type="number"] { 
            padding: 12px; 
            width: 100%; 
            margin-bottom: 14px; 
            font-size: 15px; 
            border: 1px solid #ced4da;
            border-radius: 8px;
            box-sizing: border-box;
            background: #ffffff;
        }
        input[type="number"]:focus {
            border-color: #007bff;
            outline: none;
        }
        input[type="submit"] { 
            padding: 12px; 
            width: 100%;
            background-color: #007bff; 
            color: white; 
            border: none; 
            border-radius: 8px; 
            font-size: 15px; 
            font-weight: bold;
            cursor: pointer;
            transition: background-color 0.2s ease;
        }
        input[type="submit"]:hover { 
            background-color: #0056b3; 
        }
    </style>
</head>
<body>

    <h1>Brigitte's ESP32 Webpage</h1>
    
    <div class="container">
        <!-- Card 1: Wi-Fi Scanner -->
        <div class="card scanner-card">
            <h2>Wi-Fi Scanner</h2>
            <a href="/scan" class="btn-green">Scan Wi-Fi Networks</a>
            <ul>
  )rawliteral";
  html += wifiListHTML;
  html += R"rawliteral(
            </ul>
        </div>

        <!-- Card 2: LED Delay Configuration -->
        <div class="card delay-card">
            <h2>LED Delay Configuration</h2>
            <div class="delay-display">
                Current Delay: <b>
  )rawliteral";

  html += String(blinkDelay);

  html += R"rawliteral(
            </b> ms
            </div>
            <form action="/set-delay">
                <input type="number" name="time" placeholder="Enter delay in ms" required min="50">
                <input type="submit" value="Set Delay">
            </form>
        </div>
    </div>

</body>
</html>
  )rawliteral";
  
  return html;
}

void handleRoot() {
  server.send(200, "text/html", page());
}

void handleScan() {
  WiFi.mode(WIFI_AP_STA); 
  int n = WiFi.scanNetworks();
  if (n == 0) {
    wifiListHTML = "<li>No networks found</li>";
  } else {
    wifiListHTML = ""; 
    for (int i = 0; i < n; ++i) {
      wifiListHTML += "<li>" + WiFi.SSID(i) + "</li>";
    }
  }
  WiFi.scanDelete();
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleSetDelay() {
  if (server.hasArg("time")) {
    blinkDelay = server.arg("time").toInt();
    Serial.print("New Delay Applied: ");
    Serial.println(blinkDelay);
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  delay(500);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW); 
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected Successfully!");
  server.on("/", handleRoot);
  server.on("/scan", handleScan);
  server.on("/set-delay", handleSetDelay);
  server.begin(); 
  Serial.println(WiFi.localIP());
}

void loop() {
  server.handleClient(); 
  digitalWrite(ledPin, HIGH);
  delay(blinkDelay);
  digitalWrite(ledPin, LOW);
  delay(blinkDelay);
}
