#include <DHT11.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>


#define LED_PIN 5
DHT11 dht11(4); //Use pin4 for read data

//  define the wifi and MQTT ip address
const char* ssid = "Khanh"; 
const char* password = "11111111"; 
 
const char *mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;

char myString[100];
int temperature = 0;
int humidity = 0;

//  client for wifi connection
WiFiClient espClient;
//  client for mqtt connection
PubSubClient client(espClient);

unsigned long lastMsg = 0;

void setup() {
    Serial.begin(9600);
    Serial.print("Start.");
    pinMode(LED_PIN, OUTPUT);

    //  setup wifi
    setup_wifi();

    //  mqtt client connect to mqtt broker
    client.setServer(mqtt_server, 1883);

    //  subscribe to a topic and set the callback function
    client.setCallback(callback); // callback only for subscribing
    client.subscribe("iotK66/tempANDhumi");
}

void loop() {
    // put your main code here, to run repeatedly:

    //  check wifi connection at each loop
    if(WiFi.status() != WL_CONNECTED) {
      setup_wifi();
    }

    //  check the mqtt connection at each loop
    if (!client.connected()) {
      reconnect();
      client.subscribe("iotK66/tempANDhumi");
    }
    client.loop();


    // Attempt to read the temperature and humidity values from the DHT11 sensor.
    int result = dht11.readTemperatureHumidity(temperature, humidity);


    // Check the results of the readings.
    // If the reading is successful, print the temperature and humidity values.
    // If there are errors, print the appropriate error messages.
    if (result == 0) {
        Serial.print("Temperature: ");
        Serial.print(temperature);
        Serial.print(" °C\tHumidity: ");
        Serial.print(humidity);
        Serial.println(" %");
    } else {
        // Print error message based on the error code.
        Serial.println(DHT11::getErrorString(result));
    }

    send_data();
}



void light_ON(){
  digitalWrite(LED_PIN, HIGH);
  delay(500);  
}

void light_OFF(){
  digitalWrite(LED_PIN, LOW);
  delay(500);  
}

//  this "setup_wifi()" function is the code example from "Wifi.h" library
void setup_wifi() {
  WiFi.mode(WIFI_OFF);
  delay(1000);
  //This line hides the viewing of ESP as wifi hotspot
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi");
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected successfully");
  Serial.print("connected to : "); Serial.println(ssid);
  Serial.print("IP address: "); Serial.println(WiFi.localIP());
}

void reconnect() {
  // Loop until we're reconnected
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");

    // Create a random client ID
    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);
    // Attempt to connect
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      // Wait 5 seconds before retrying
      delay(5000);
    }
  }
}

void callback(char* topic, byte* payload, unsigned int length) {
  light_ON();
  light_OFF();
}

void send_data(){
  sprintf(myString, "Temperature: %d and Humidity: %d", temperature, humidity);
  client.publish("iotK66/tempANDhumi", myString);
}