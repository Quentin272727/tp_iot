const int BTN_ARRIVEE = 33, BTN_DEPART = 25;

const int LED_1 = 18, LED_2 = 22, SERVO_PIN = 19;

// Rapports cycliques PWM pour les positions du servo
const int POS_OUVERT = 1800, POS_FERME = 4915;

int etat = 0; // 0 : repos, 1 : pré-alerte, 2 : barrière fermée
unsigned long tAlerte = 0;

void setup() {
  pinMode(BTN_ARRIVEE, INPUT_PULLUP);
  pinMode(BTN_DEPART, INPUT_PULLUP);
  pinMode(LED_1, OUTPUT);
  pinMode(LED_2, OUTPUT);

  // Initialisation PWM du servo et position ouverte au démarrage
  ledcAttach(SERVO_PIN, 50, 16);
  ledcWrite(SERVO_PIN, POS_OUVERT);
}

void loop() {
  // Détection du train -> passage en pré-alerte
  if (etat == 0 && digitalRead(BTN_ARRIVEE) == LOW) {
    etat = 1;
    tAlerte = millis();
  } 
  // Après 3 s de pré-alerte -> fermeture de la barrière
  else if (etat == 1 && millis() - tAlerte >= 3000) {
    ledcWrite(SERVO_PIN, POS_FERME);
    etat = 2;
  } 
  // Train passé -> réouverture de la barrière
  else if (etat == 2 && digitalRead(BTN_DEPART) == LOW) {
    ledcWrite(SERVO_PIN, POS_OUVERT);
    etat = 0;
  }

  // Clignotement alterné des LEDs toutes les 400 ms 
  if (etat == 0) {
    digitalWrite(LED_1, LOW);
    digitalWrite(LED_2, LOW);
  } else {
    bool alt = (millis() / 400) % 2;
    digitalWrite(LED_1, alt);
    digitalWrite(LED_2, !alt);
  }
}