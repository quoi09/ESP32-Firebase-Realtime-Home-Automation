//Firebase functions: https://github.com/mobizt/Firebase-ESP32/blob/master/src/README.md

#include <WiFi.h>
#include <FirebaseESP32.h>

// Thêm thông tin WiFi
#define WIFI_SSID "         "                                                       //(1/4)
#define WIFI_PASSWORD "      "                                              //(2/4)

// Thêm thông tin Firebase
#define FIREBASE_HOST "        "          //(3/4)
#define FIREBASE_AUTH "         "                //(4/4)

// Chân GPIO của ESP32
int LED01 = 4, LED02= 18, LED03= 5, LED04= 2 ;
int temp = 0, hum= 0;

// Khởi tạo Firebase
FirebaseData firebaseData;
FirebaseAuth auth;
FirebaseConfig config;
String path = "/";

void setup() {
  pinMode(LED01, OUTPUT); // Cài đặt chân LED là OUTPUT
  pinMode(LED02, OUTPUT);
  pinMode(LED03, OUTPUT);
  pinMode(LED04, OUTPUT);

  digitalWrite(LED01, LOW); // Tắt LED ban đầu
  digitalWrite(LED02, LOW);
  digitalWrite(LED03, LOW);
  digitalWrite(LED04, LOW);

  Serial.begin(115200); // Khởi tạo Serial Monitor với baud rate 115200
 
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD); // Kết nối WiFi
  // Chờ kết nối WiFi
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected.");

  // Cấu hình Firebase
  config.host = FIREBASE_HOST;
  config.signer.tokens.legacy_token = FIREBASE_AUTH;

  // Kết nối Firebase
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void loop() {

  int Tcurrent= millis();
  int TpreviousTemp= 0;
  int TpreviousHum= 0;

// cap nhat nhiet do, do am len Firebase
  if(Tcurrent - TpreviousTemp >= 3000){   // cap nhat nhiet do sau 3s
    TpreviousTemp= Tcurrent;
    temp= random(20,40);       // random nhiet do

    if (Firebase.setInt(firebaseData, "/TT-IOT/Temp", temp)) {
      Serial.print("Temp is sent to Firebase: ");
      Serial.println(temp);
    } else {
      Serial.print("Failed to send Temp: ");
      Serial.println(firebaseData.errorReason());
    }
  }

  if(Tcurrent - TpreviousHum >= 5000){    // cap nhat do am sau 5s
    TpreviousHum= Tcurrent;
    hum= random(20,30);                   // random do am 

    if (Firebase.setInt(firebaseData, "/TT-IOT/Hum", hum)){
      Serial.print ("Hum is sent to Firebase: ");
      Serial.println(hum);
    } else {
      Serial.print("Failed to send Hum: ");
      Serial.println(firebaseData.errorReason());
    }
  }

  // Nhận lệnh điều khiển đèn từ Firebase
  if (Firebase.getInt(firebaseData, "/TT-IOT/Bulb01")) {
    int L1 = firebaseData.intData();
    if( L1 == 1)
      digitalWrite(LED01, HIGH);
    else
      digitalWrite(LED01, LOW);
    Serial.println(L1 ? "LED01 is ON" : "LED01 is OFF");
  } else {
    Serial.print("Failed to get LED01: ");
    Serial.println(firebaseData.errorReason());
  }

  if (Firebase.getInt(firebaseData, "/TT-IOT/Bulb02")){
    int L2= firebaseData.intData();
    if(L2==1)
      digitalWrite(LED02, HIGH);
    else
      digitalWrite(LED02, LOW);
    Serial.println(L2 ? "LED02 is ON" : "LED02 is OFF");
  } else {
    Serial.print("Failed to get LED02: ");
    Serial.println(firebaseData.errorReason());
  }

   if (Firebase.getInt(firebaseData, "/TT-IOT/Bulb03")){
    int L3= firebaseData.intData();
    if(L3==1)
      digitalWrite(LED03, HIGH);
    else
      digitalWrite(LED03, LOW);
    Serial.println(L3 ? "LED03 is ON" : "LED03 is OFF");
  } else {
    Serial.print("Failed to get LED03: ");
    Serial.println(firebaseData.errorReason());
  }

   if (Firebase.getInt(firebaseData, "/TT-IOT/Bulb04")){
    int L4= firebaseData.intData();
    if(L4==1)
      digitalWrite(LED04, HIGH);
    else
      digitalWrite(LED04, LOW);
    Serial.println(L4 ? "LED04 is ON" : "LED04 is OFF");
  } else {
    Serial.print("Failed to get LED04: ");
    Serial.println(firebaseData.errorReason());
  }

  delay(1000); //delay 1s đọc 1 lần
}