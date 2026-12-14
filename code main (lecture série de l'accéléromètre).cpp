#include <Arduino.h>
#include <Wire.h>

// Bus I2C2 des capteurs embarques sur B-L475E-IOT01A : SDA = PB11, SCL = PB10
TwoWire sensorI2C(PB11, PB10);

static constexpr uint8_t LSM6DSL_ADDR = 0x6A;
static constexpr uint8_t REG_WHO_AM_I = 0x0F;
static constexpr uint8_t REG_CTRL1_XL = 0x10;
static constexpr uint8_t REG_OUTX_L_XL = 0x28;

uint8_t readReg(uint8_t reg) {
  sensorI2C.beginTransmission(LSM6DSL_ADDR);
  sensorI2C.write(reg);
  sensorI2C.endTransmission(false);
  sensorI2C.requestFrom(LSM6DSL_ADDR, (uint8_t)1);
  return sensorI2C.available() ? sensorI2C.read() : 0;
}

void writeReg(uint8_t reg, uint8_t val) {
  sensorI2C.beginTransmission(LSM6DSL_ADDR);
  sensorI2C.write(reg);
  sensorI2C.write(val);
  sensorI2C.endTransmission(true);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  sensorI2C.begin();
  sensorI2C.setClock(400000);

  uint8_t who = readReg(REG_WHO_AM_I);
  Serial.print("WHO_AM_I = 0x");
  Serial.println(who, HEX);

  if (who != 0x6A) {
    Serial.println("Erreur : LSM6DSL non detecte sur I2C2 (0x6A).");
    while (true) {
      delay(1000);
    }
  }

  // ODR = 104 Hz (0x40), pleine echelle +/-2g (0x00) -> 0x40
  writeReg(REG_CTRL1_XL, 0x40);
  Serial.println("LSM6DSL initialise (+/-2g, 104 Hz).");
}

void loop() {
  sensorI2C.beginTransmission(LSM6DSL_ADDR);
  sensorI2C.write(REG_OUTX_L_XL);
  sensorI2C.endTransmission(false);
  sensorI2C.requestFrom(LSM6DSL_ADDR, (uint8_t)6);

  if (sensorI2C.available() == 6) {
    uint8_t xL = sensorI2C.read();
    uint8_t xH = sensorI2C.read();
    uint8_t yL = sensorI2C.read();
    uint8_t yH = sensorI2C.read();
    uint8_t zL = sensorI2C.read();
    uint8_t zH = sensorI2C.read();

    int16_t rawX = (int16_t)((xH << 8) | xL);
    int16_t rawY = (int16_t)((yH << 8) | yL);
    int16_t rawZ = (int16_t)((zH << 8) | zL);

    // Sensibilite +/-2g : 0.061 mg / LSB = 0.000061 g / LSB
    float ax = rawX * 0.000061f;
    float ay = rawY * 0.000061f;
    float az = rawZ * 0.000061f;

    Serial.print("X: ");
    Serial.print(ax, 3);
    Serial.print(" g | Y: ");
    Serial.print(ay, 3);
    Serial.print(" g | Z: ");
    Serial.print(az, 3);
    Serial.println(" g");
  }

  delay(1000);
}