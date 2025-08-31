// ================== Khai báo thư viện ==================
#include "BluetoothSerial.h"
BluetoothSerial SerialBT;

// ================== Khai báo chân động cơ ==================
#define ENA 2
#define IN1 4
#define IN2 5
#define IN3 18
#define IN4 19
#define ENB 21

// ================== Biến toàn cục ==================
int Speed = 255;   // tốc độ (0-255 cho analogWrite)
char command = 'S'; // lưu lệnh nhận từ Bluetooth

// ================== Queue để truyền dữ liệu giữa task ==================
QueueHandle_t commandQueue;

// ================== Nguyên mẫu hàm ==================
void TaskBluetooth(void *pvParameters);
void TaskProcessCommand(void *pvParameters);
void TaskMotorControl(void *pvParameters);

// ================== Setup ==================
void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_Car"); // Tên Bluetooth

  // Khởi tạo chân motor
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Tạo hàng đợi để truyền lệnh
  commandQueue = xQueueCreate(5, sizeof(char));

  // Tạo các task FreeRTOS
  xTaskCreate(TaskBluetooth, "Bluetooth Task", 2048, NULL, 2, NULL);
  xTaskCreate(TaskProcessCommand, "Process Command Task", 2048, NULL, 2, NULL);
  xTaskCreate(TaskMotorControl, "Motor Control Task", 2048, NULL, 1, NULL);
}

void loop() {
  // Không dùng loop nữa vì đã có FreeRTOS quản lý
}

// ================== TASK: Nhận dữ liệu Bluetooth ==================
void TaskBluetooth(void *pvParameters) {
  char recvChar;
  while (1) {
    if (SerialBT.available()) {
      recvChar = SerialBT.read();
      Serial.print("Nhan lenh: ");
      Serial.println(recvChar);
      xQueueSend(commandQueue, &recvChar, portMAX_DELAY);
    }
    vTaskDelay(20 / portTICK_PERIOD_MS); 
  }
}

// ================== TASK: Xử lý lệnh ==================
void TaskProcessCommand(void *pvParameters) {
  char recvChar;
  while (1) {
    if (xQueueReceive(commandQueue, &recvChar, portMAX_DELAY) == pdTRUE) {
      command = recvChar;
    }
    vTaskDelay(20 / portTICK_PERIOD_MS);
  }
}

// ================== TASK: Điều khiển động cơ ==================
void TaskMotorControl(void *pvParameters) {
  while (1) {
    switch (command) {
      case 'U': carForward(); break;
      case 'D': carBackward(); break;
      case 'L': carLeft(); break;
      case 'R': carRight(); break;
      default:  carStop(); break;
    }
    vTaskDelay(50 / portTICK_PERIOD_MS); 
  }
}

// ================== HÀM ĐIỀU KHIỂN MOTOR ==================
void carForward() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void carBackward() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void carLeft() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void carRight() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void carStop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
