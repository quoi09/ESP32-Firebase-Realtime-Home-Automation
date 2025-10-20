# 🔥 ESP32 Firebase Realtime Home Automation

## 🧩 Giới thiệu
Dự án này mô phỏng một **hệ thống nhà thông minh (Smart Home IoT)** sử dụng **ESP32** kết hợp với **Firebase Realtime Database**.  
ESP32 có thể **gửi dữ liệu cảm biến (nhiệt độ, độ ẩm)** và **nhận lệnh điều khiển LED** thông qua **Firebase** theo thời gian thực.

Hệ thống có thể mở rộng để điều khiển các thiết bị điện khác (quạt, cửa, cảm biến chuyển động, …).

---

## ⚙️ Thành phần chính
- **ESP32**: Vi điều khiển WiFi, gửi/nhận dữ liệu với Firebase.
- **Firebase Realtime Database**: Lưu trữ dữ liệu nhiệt độ, độ ẩm và trạng thái thiết bị.
- **Arduino IDE**: Dùng để lập trình ESP32.
- **WiFi Router**: Kết nối mạng Internet cho ESP32.
- **Web Dashboard (HTML/CSS/JS)** *(tùy chọn)*: Hiển thị dữ liệu và điều khiển LED từ trình duyệt.

---

## 🔌 Sơ đồ kết nối phần cứng
| Linh kiện | GPIO | Chức năng |
|------------|------|-----------|
| LED 1 | GPIO 4  | Bulb01 |
| LED 2 | GPIO 18 | Bulb02 |
| LED 3 | GPIO 5  | Bulb03 |
| LED 4 | GPIO 2  | Bulb04 |



## 🧠 Nguyên lý hoạt động
- ESP32 kết nối WiFi → Firebase.  
- Mỗi 3 giây gửi giá trị **Temp** (ngẫu nhiên 20–40°C).  
- Mỗi 5 giây gửi giá trị **Hum** (ngẫu nhiên 20–30%).  
- ESP32 đọc dữ liệu từ các node:
```

/TT-IOT/Bulb01
/TT-IOT/Bulb02
/TT-IOT/Bulb03
/TT-IOT/Bulb04

```
để **bật/tắt LED** tương ứng theo giá trị (0 = Tắt, 1 = Bật).

---

## 📦 Cấu trúc dự án
```

ESP32-Firebase-Realtime-Home-Automation/
│
├── ESP32_Firebase.ino          # Code chính cho ESP32
├── web/                        # Thư mục chứa giao diện web (HTML, CSS, JS)
│   ├── index.html
│   ├── style.css
│   └── app.js
├── README.md
└── .gitignore

````

---

## 🧰 Cấu hình Firebase
<img width="510" height="335" alt="image" src="https://github.com/user-attachments/assets/a0914df0-128d-484a-a699-4bdd30d3df95" />

1. Truy cập [https://console.firebase.google.com](https://console.firebase.google.com)
2. Tạo **Firebase Realtime Database**
3. Lấy:
   - **Host (Database URL)** → dạng `https://<tên-dự-án>.firebaseio.com/`
   - **Secret (Database Secret / Legacy Token)** tại phần *Project Settings → Service Accounts*
4. Dán các thông tin này vào file code:
   ```cpp
   #define FIREBASE_HOST "https://ten-du-an.firebaseio.com/"
   #define FIREBASE_AUTH "token_legacy"
````

---

## 🌐 Cấu hình WiFi

Cập nhật tên và mật khẩu WiFi của bạn trong code:

```cpp
#define WIFI_SSID "Ten_WiFi"
#define WIFI_PASSWORD "Mat_Khau_WiFi"
```

---

## 🔧 Cài đặt thư viện

Trong **Arduino IDE**, cài đặt:

* [Firebase ESP32 by Mobizt](https://github.com/mobizt/Firebase-ESP32)
* WiFi.h (tích hợp sẵn trong ESP32 core)

Cấu hình board:

```
Tools → Board → ESP32 Dev Module
Tools → Upload Speed: 115200
```

---

## 🚀 Upload chương trình

1. Kết nối ESP32 với máy tính qua USB
2. Chọn cổng:

   ```
   Tools → Port → COMx (ESP32)
   ```
3. Nhấn **Upload (→)** để nạp chương trình
4. Mở **Serial Monitor (Ctrl+Shift+M)** để kiểm tra log:

   ```
   WiFi connected.
   Temp is sent to Firebase: 31
   Hum is sent to Firebase: 25
   LED01 is ON
   LED02 is OFF
   ```

---

## 💡 Firebase Realtime Database Structure

```json
{
  "TT-IOT": {
    "Temp": 28,
    "Hum": 25,
    "Bulb01": 1,
    "Bulb02": 0,
    "Bulb03": 1,
    "Bulb04": 0
  }
}
```

---

## 🕹️ Giao diện Web (Tùy chọn)
<img width="1355" height="691" alt="image" src="https://github.com/user-attachments/assets/4f0a9a53-0108-4b79-aca4-f9fd3de202c4" />



Web hiển thị dữ liệu và cho phép bật/tắt LED trực tiếp từ trình duyệt.
Khi thay đổi giá trị LED trên web, Firebase cập nhật ngay và ESP32 phản hồi trong thời gian thực.

---



