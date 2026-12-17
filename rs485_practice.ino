#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

#define DIR_PIN 2
#define SLAVE1_ID 0x01
#define SLAVE2_ID 0x02
#define SLAVE3_ID 0x03

Adafruit_MPU6050 mpu;

void setup() {
  pinMode(DIR_PIN, OUTPUT);
  digitalWrite(DIR_PIN, LOW); // Varsayılan: Dinleme Modu (RE=0, DE=0)
  Serial.begin(9600);         // Donanımsal UART
  pinMode(LED_BUILTIN, OUTPUT);
  if(!mpu.begin())
  {

  }



}

void loop() {
  if (Serial.available() >= 5) {
    if (Serial.read() == 0x02) { // STX yakalandı mı?
      byte address = Serial.read();
      byte command = Serial.read();
      byte checksum = Serial.read();
      byte etx = Serial.read();
      
      // Veri doğrulama
      if (address == SLAVE1_ID && etx == 0x03 && (address ^ command) == checksum) {
        
        // Komutu İşle
        if (command == 0x10) digitalWrite(LED_BUILTIN, HIGH);
        else if (command == 0x20) digitalWrite(LED_BUILTIN, LOW);
        
        // Cevap (ACK) Gönder
       // delay(2500);
        digitalWrite(DIR_PIN, HIGH); // Yazma Moduna Geç, RS-485 özelinde olan yer burası
        delay(500);       // Sürücü entegrenin toparlanması için minik bir nefes
        
        Serial.write(0x02); // STX
        Serial.write(0x01); // Başarılı (ACK)
        Serial.write(0x03); // ETX
        //Serial.write(0xFDCBA);
        
        Serial.flush(); // KRİTİK: UART donanım tamponu tamamen boşalana, verinin tüm bitleri kablodan çıkana kadar bekle!
        
        digitalWrite(DIR_PIN, LOW); // Hemen Dinleme Moduna geri dön
      }

       if (address == SLAVE2_ID && etx == 0x03 && (address ^ command) == checksum) {
        
        // Komutu İşle
        if (command == 0x10) digitalWrite(LED_BUILTIN, HIGH);
        else if (command == 0x20) digitalWrite(LED_BUILTIN, LOW);
        
        // Cevap (ACK) Gönder
       // delay(2500);
        digitalWrite(DIR_PIN, HIGH); // Yazma Moduna Geç, RS-485 özelinde olan yer burası
        delay(500);       // Sürücü entegrenin toparlanması için minik bir nefes
        
        Serial.write(0x02); // STX
        Serial.write(0x02); // Başarılı (ACK)
        Serial.write(0x03); // ETX
        //Serial.write(0xFDCBA);
        
        Serial.flush(); // KRİTİK: UART donanım tamponu tamamen boşalana, verinin tüm bitleri kablodan çıkana kadar bekle!
        
        digitalWrite(DIR_PIN, LOW); // Hemen Dinleme Moduna geri dön
      }

       if (address == SLAVE3_ID && etx == 0x03 && (address ^ command) == checksum) {
        int i = 0;
        // Komutu İşle
        if (command == 0x10) digitalWrite(LED_BUILTIN, HIGH);
        else if (command == 0x20) digitalWrite(LED_BUILTIN, LOW);
        
        sensors_event_t a, g, temp;
        mpu.getEvent(&a, &g, &temp);

        int16_t x_ivme = a.acceleration.x * 100;
        int16_t y_ivme = a.acceleration.y * 100;
        int16_t z_ivme = a.acceleration.z * 100;

        int16_t x_egim = g.gyro.x * 100;
        int16_t y_egim = g.gyro.y * 100;
        int16_t z_egim = g.gyro.z * 100;

        byte acc_data_high_x = (x_ivme >> 8) & 0xFF;
        byte acc_data_low_x = x_ivme & 0xFF;

        byte acc_data_high_y = (y_ivme >> 8) & 0xFF;
        byte acc_data_low_y = y_ivme & 0xFF;

        byte acc_data_high_z = (z_ivme >> 8) & 0xFF;
        byte acc_data_low_z = z_ivme & 0xFF;

        byte gyro_data_high_x = (x_egim >> 8) & 0xFF;
        byte gyro_data_low_x = x_egim & 0xFF;

        byte gyro_data_high_y = (y_egim >> 8) & 0xFF;
        byte gyro_data_low_y = y_egim & 0xFF;

        byte gyro_data_high_z = (z_egim >> 8) & 0xFF;
        byte gyro_data_low_z = z_egim & 0xFF;

        byte response_checksum = SLAVE3_ID ^ command ^ 
                         acc_data_high_x ^ acc_data_low_x ^ 
                         acc_data_high_y ^ acc_data_low_y ^ 
                         acc_data_high_z ^ acc_data_low_z ^ 
                         gyro_data_high_x ^ gyro_data_low_x ^ 
                         gyro_data_high_y ^ gyro_data_low_y ^ 
                         gyro_data_high_z ^ gyro_data_low_z;

        digitalWrite(DIR_PIN, HIGH);
        delayMicroseconds(10);


        Serial.write(0x02); // STX
        Serial.write(SLAVE3_ID); // Başarılı (ACK)
        Serial.write(command);
        Serial.write(acc_data_high_x);
        Serial.write(acc_data_low_x);
        Serial.write(acc_data_high_y);
        Serial.write(acc_data_low_y);
        Serial.write(acc_data_high_z);
        Serial.write(acc_data_low_z);
        Serial.write(gyro_data_high_x);
        Serial.write(gyro_data_low_x);
        Serial.write(gyro_data_high_y);
        Serial.write(gyro_data_low_y);
        Serial.write(gyro_data_high_z);
        Serial.write(gyro_data_low_z);
        Serial.write(response_checksum);
        Serial.write(etx); // ETX
        Serial.flush(); // KRİTİK: UART donanım tamponu tamamen boşalana, verinin tüm bitleri kablodan çıkana kadar bekle!
        //delay(1000);

        

        //Serial.write(0xFDCBA);
        
        digitalWrite(DIR_PIN, LOW); // Hemen Dinleme Moduna geri dön
      }
    }
  }
}