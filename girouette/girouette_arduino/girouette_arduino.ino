// Projet Sciences de l'Ingénieur (EIGSI) — Voile inclusive (HANSA 303)
// Groupe Girouette — Lecture du capteur d'angle 360° TOPVR MRV24-360 sur Arduino (Mega 2560 / Uno)
//
// Câblage :
//   Fil ROUGE -> 5V   (alimentation +5V)
//   Fil NOIR  -> GND  (masse)
//   Fil BLEU  -> A0   (sortie analogique 0-5V)
//
// Moniteur Série (9600 bauds) :
//   Envoyer 'z' ou '0' -> définir la position actuelle comme 0° (vent debout / face)
//   Envoyer 'r'        -> revenir au 0° brut du capteur

const int PIN_POT = A0;
const bool INVERSER_SENS = false;   // Passer à true si tribord et bâbord sont inversés
float offsetDeg = 0.0;

const char* secteurVent(float angle) {
  if (angle >= 340.0 || angle < 20.0) return "Vent debout (face)";
  if (angle < 70.0)                   return "Vent de tribord avant (pres)";
  if (angle < 110.0)                  return "Vent de tribord (travers)";
  if (angle < 160.0)                  return "Vent de tribord arriere (largue)";
  if (angle < 200.0)                  return "Vent arriere";
  if (angle < 250.0)                  return "Vent de babord arriere (largue)";
  if (angle < 290.0)                  return "Vent de babord (travers)";
  return "Vent de babord avant (pres)";
}

void setup() {
  Serial.begin(9600);
  Serial.println("Girouette prete | Commandes : 'z' ou '0' = definir 0 deg (face) | 'r' = 0 deg brut");
}

void loop() {
  int valeur = analogRead(PIN_POT);           // 0 à 1023
  float tension = valeur * (5.0 / 1023.0);    // 0.00 à 5.00 V
  float angleBrut = valeur * (360.0 / 1023.0);
  if (INVERSER_SENS) {
    angleBrut = 360.0 - angleBrut;
  }

  // Remise à zéro depuis le Moniteur Série
  while (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'z' || cmd == 'Z' || cmd == '0') {
      offsetDeg = angleBrut;
      Serial.println(">>> Zero defini sur la position actuelle (Vent debout = 0.0 deg)");
    } else if (cmd == 'r' || cmd == 'R') {
      offsetDeg = 0.0;
      Serial.println(">>> Retour au zero brut du capteur");
    }
  }

  // Angle recalé entre 0.0 et 360.0 deg
  float angle = angleBrut - offsetDeg;
  if (angle < 0.0) angle += 360.0;
  if (angle >= 360.0) angle -= 360.0;

  Serial.print("Angle: ");
  Serial.print(angle, 1);
  Serial.print(" deg | ");
  Serial.print(secteurVent(angle));
  Serial.print("  (ADC: ");
  Serial.print(valeur);
  Serial.print(", ");
  Serial.print(tension, 2);
  Serial.println(" V)");

  delay(200);
}
