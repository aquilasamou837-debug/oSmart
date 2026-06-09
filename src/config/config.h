// ================================================================
//  O-Smart ESP32 — config/config.h
//  Pins, seuils, constantes et intervalles
//  Mis à jour selon câblage confirmé — ESP32 DevKit V1 30 broches
// ================================================================
#pragma once

// ----------------------------------------------------------------
//  STRUCTURE DONNÉES SYSTÈME (partagée entre tous les modules)
// ----------------------------------------------------------------
struct SystemData {
  // Réservoir
  int     niveauReservoir;     // % (0-100)

  // Sources d'énergie
  float   tensionPV;           // V (panneau solaire DC)
  float   tensionSBEE;         // V (réseau électrique AC)
  float   tensionGroupe;       // V (groupe électrogène AC)
  float   tensionAC3;          // V (Pompe)
  int     sourceActive;        // 0=PV, 1=SBEE, 2=Groupe

  // Mesures électriques
  float   tension;             // V (INA219)
  float   intensite;           // A (INA219)
  float   puissance;           // W (INA219)
  float   consommation;        // kWh (cumulé)
  float   courantAC;           // A (ZMCT103C)

  // Température
  float   temperature;         // °C (LM35DZ)

  // Batterie
  int     batteryLevel;        // % (0-100)
  float   batteryVoltage;      // V

  // Pompe
  bool    pompeActive;         // true = ON
  bool    modeAuto;            // true = AUTO, false = MANUEL

  // Ventilateur
  int     fanSpeed;            // 0-255 (PWM)
  int     fanRPM;              // tours/min (tachymètre)

  // Communication
  bool    simPret;             // true = SIM OK

  // Alertes
  bool    alerteActive;        // true = alerte en cours
  int     alerteCode;          // code de l'alerte active
  char    alerteMsg[64];       // message alerte

  // Heure
  unsigned long heureMs;       // millis() courant
  int     heure;
  int     minute;
  int     seconde;
};

// ----------------------------------------------------------------
//  PINS — Écran TFT ILI9341 (SPI)
// ----------------------------------------------------------------
#define TFT_MOSI    23   // D23
#define TFT_MISO    19   // D19
#define TFT_SCLK    18   // D18
#define TFT_CS      15   // D15
#define TFT_DC       2   // D2
#define TFT_RST      4   // D4

// ----------------------------------------------------------------
//  PINS — Capteur ultrasons JSN-SR04T (étanche)
// ----------------------------------------------------------------
#define ULTRASONIC_TRIG      27   // D27
#define ULTRASONIC_ECHO      16   // RX2
#define RESERVOIR_HEIGHT_CM  150  // Hauteur totale réservoir (cm)
#define RESERVOIR_SEUIL_BAS   20  // % niveau bas → alerte

// ----------------------------------------------------------------
//  PINS — Capteurs tension AC (ZMPT101B — diviseurs résistifs)
// ----------------------------------------------------------------
#define PIN_VOLTAGE_AC1     36   // VP  — Tension AC source 1 (SBEE)
#define PIN_VOLTAGE_AC2     39   // VN  — Tension AC source 2 (Groupe)
#define PIN_VOLTAGE_AC3     35   // D35 — Tension AC source 3 (Pompe)
#define VOLTAGE_AC_RATIO    11.0 // Ratio pont diviseur ZMPT101B
#define ADC_REF_VOLTAGE      3.3

// ----------------------------------------------------------------
//  PINS — Capteur tension DC (batterie / PV)
// ----------------------------------------------------------------
#define PIN_VOLTAGE_DC      32   // D32
#define VOLTAGE_DC_RATIO    11.0 // Ratio pont diviseur (ex: R1=100k, R2=10k)
#define BATTERY_MAX_V       12.6 // V batterie pleine
#define BATTERY_MIN_V       10.5 // V batterie vide
#define BATTERY_SEUIL_BAS   20   // % → alerte

// ----------------------------------------------------------------
//  PINS — Capteur courant AC (ZMCT103C)
// ----------------------------------------------------------------
#define PIN_CURRENT_AC      33   // D33
#define ZMCT_BURDEN_OHM    200   // Résistance burden (Ω)
#define ZMCT_TURNS         1000  // Rapport de transformation

// ----------------------------------------------------------------
//  PINS — Capteur température (LM35DZ)
// ----------------------------------------------------------------
#define PIN_LM35            34   // D34
#define LM35_MV_PER_DEG     10.0 // 10mV par °C
#define TEMP_MAX_C          70.0 // °C → alerte surchauffe

// ----------------------------------------------------------------
//  I2C — Bus partagé SDA/SCL
// ----------------------------------------------------------------
#define I2C_SDA             21   // D21
#define I2C_SCL             22   // D22

// ----------------------------------------------------------------
//  I2C — INA219 (tension + courant DC)
// ----------------------------------------------------------------
#define INA219_ADDR         0x40

// ----------------------------------------------------------------
//  I2C — PCF8574 (relais + LEDs + boutons)
//  2 modules suffisent : 8 relais + 4 LEDs + 3 boutons = 15 pins
// ----------------------------------------------------------------
#define PCF8574_ADDR_1      0x20  // Relais 1 à 8
#define PCF8574_ADDR_2      0x21  // LEDs 1-4 + Boutons 1-3

// PCF8574 #1 (0x20) — Relais 1 à 8
#define RELAY_1             0     // P0
#define RELAY_2             1     // P1
#define RELAY_3             2     // P2
#define RELAY_4             3     // P3
#define RELAY_5             4     // P4
#define RELAY_6             5     // P5
#define RELAY_7             6     // P6
#define RELAY_8             7     // P7

// PCF8574 #2 (0x21) — LEDs + Boutons
#define LED_1               0     // P0
#define LED_2               1     // P1
#define LED_3               2     // P2
#define LED_4               3     // P3
#define BTN_1               4     // P4
#define BTN_2               5     // P5
#define BTN_3               6     // P6
// P7 libre

#define RELAY_ACTIVE_LOW    true  // Relais actif à LOW

// ----------------------------------------------------------------
//  PINS — Ventilateur (PWM + tachymètre)
// ----------------------------------------------------------------
#define PIN_FAN_PWM         25   // D25
#define PIN_FAN_TACH        17   // TX2
#define FAN_PWM_CHANNEL      0   // Canal LEDC ESP32
#define FAN_PWM_FREQ       5000  // Hz
#define FAN_PWM_BITS           8 // Résolution (0-255)

// ----------------------------------------------------------------
//  PINS — Buzzer
// ----------------------------------------------------------------
#define PIN_BUZZER          26   // D26
#define BUZZER_PWM_CHANNEL   1   // Canal LEDC ESP32

// ----------------------------------------------------------------
//  MODULE SIM800L EVB V2.3 (UART2)
// ----------------------------------------------------------------
#define SIM_RX              13   // D13 ← TXD SIM800L
#define SIM_TX              14   // D14 → RXD SIM800L
#define SIM_BAUD          9600
#define ALERT_PHONE   "+2290151577117"  // Numéro SMS alertes

// ----------------------------------------------------------------
//  MQTT — Topics
// ----------------------------------------------------------------
#define MQTT_TOPIC_DATA            "osmart/data"
#define MQTT_TOPIC_CMD_POMPE       "osmart/cmd/pompe"
#define MQTT_TOPIC_CMD_MODE        "osmart/cmd/mode"
#define MQTT_TOPIC_CMD_RESET_CONSO "osmart/cmd/reset_conso"
#define MQTT_TOPIC_ALERT           "osmart/alert"
#define MQTT_PORT                  1883

// ----------------------------------------------------------------
//  INTERVALLES TIMERS (millisecondes)
// ----------------------------------------------------------------
#define SENSOR_INTERVAL_MS      2000  // Lecture capteurs : 2 s
#define DISPLAY_INTERVAL_MS     1000  // Rafraîchissement TFT : 1 s
#define MQTT_INTERVAL_MS        5000  // Envoi MQTT : 5 s
#define SCHEDULER_INTERVAL_MS   1000  // Machine d'état : 1 s
#define ALERT_INTERVAL_MS       3000  // Vérification alertes : 3 s

// ----------------------------------------------------------------
//  CODES ALERTES
// ----------------------------------------------------------------
#define ALERTE_AUCUNE           0
#define ALERTE_NIVEAU_BAS       1  // Réservoir < seuil
#define ALERTE_BATTERIE_FAIBLE  2  // Batterie < seuil
#define ALERTE_SURCHARGE        3  // Intensité trop élevée
#define ALERTE_PAS_SOURCE       4  // Aucune source disponible
#define ALERTE_POMPE_ECHEC      5  // Pompe commandée mais pas de débit
#define ALERTE_TEMPERATURE      6  // Température > seuil

// ----------------------------------------------------------------
//  SEUILS ÉLECTRIQUES
// ----------------------------------------------------------------
#define TENSION_AC_MIN        180.0 // V min AC considéré actif
#define TENSION_PV_MIN        10.0  // V min DC/PV considéré actif
#define INTENSITE_MAX_A       15.0  // A → alerte surcharge
