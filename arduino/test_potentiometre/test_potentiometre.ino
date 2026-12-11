/*
 * Projet Sciences de l'Ingénieur — Voile inclusive (HANSA 303)
 * Test rapide du capteur d'angle / potentiomètre magnétique 360° TOPVR MRV24-360
 * Carte cible : ELEGOO MEGA 2560 R3 (compatible Arduino Mega 2560 / Uno)
 *
 * === CÂBLAGE (TOPVR MRV24-360 : VCC 5V, OUT 0-5V) ===
 *   Fil ROUGE -> 5V   (alimentation +5V)
 *   Fil NOIR  -> GND  (masse)
 *   Fil BLEU  -> A0   (sortie analogique 0-5V)
 *
 * ATTENTION : capteur magnétique à effet Hall alimenté en 5V.
 * Ne pas inverser les fils ROUGE (5V) et NOIR (GND) !
 *
 * === UTILISATION ===
 * 1. Téléverser ce sketch sur la carte ELEGOO MEGA 2560 R3.
 * 2. Ouvrir le Moniteur Série (ou le Traceur Série) à 115200 bauds.
 * 3. Faire tourner lentement l'axe sur un tour complet (360°) :
 *    - La valeur brute doit varier de ~0 à ~1023 sans décrochage.
 *    - La tension doit couvrir ~0.00 V à ~5.00 V.
 *    - L'angle doit parcourir 0° à 360° de façon continue.
 */

const uint8_t PIN_POTENTIOMETRE = A0;
const uint8_t NB_ECHANTILLONS = 10;        // Moyennage léger contre le bruit
const unsigned long PERIODE_MS = 150;      // Période d'affichage (ms)
const float TENSION_REF = 5.0;             // Référence ADC 5V sur Mega 2560

// Suivi des extrema depuis le démarrage pour vérifier la plage complète
int valeurMin = 1023;
int valeurMax = 0;
unsigned long dernierAffichage = 0;

// Activez true pour afficher uniquement l'angle et la valeur brute (Traceur Série)
const bool MODE_TRACEUR_SERIE = false;

int lireMoyenneADC(uint8_t broche, uint8_t n) {
  long somme = 0;
  for (uint8_t i = 0; i < n; i++) {
    somme += analogRead(broche);
    delay(2);
  }
  return (int)(somme / n);
}

const char* secteurRelatif(float angleDeg) {
  if (angleDeg < 22.5 || angleDeg >= 337.5) return "Face (0°)";
  if (angleDeg < 67.5)  return "Avant-Tribord";
  if (angleDeg < 112.5) return "Tribord (90°)";
  if (angleDeg < 157.5) return "Arriere-Tribord";
  if (angleDeg < 202.5) return "Arriere (180°)";
  if (angleDeg < 247.5) return "Arriere-Babord";
  if (angleDeg < 292.5) return "Babord (270°)";
  return "Avant-Babord";
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    ; // Attente port série si nécessaire
  }

  pinMode(PIN_POTENTIOMETRE, INPUT);

  if (!MODE_TRACEUR_SERIE) {
    Serial.println(F("=========================================================="));
    Serial.println(F(" Test potentiometre 360° TOPVR MRV24-360 (ELEGOO Mega 2560)"));
    Serial.println(F(" Cablage : Rouge->5V | Noir->GND | Bleu->A0"));
    Serial.println(F(" Tournez l'axe sur 360° pour verifier la plage 0..1023."));
    Serial.println(F("=========================================================="));
  }
}

void loop() {
  unsigned long maintenant = millis();
  if (maintenant - dernierAffichage < PERIODE_MS) {
    return;
  }
  dernierAffichage = maintenant;

  int brut = lireMoyenneADC(PIN_POTENTIOMETRE, NB_ECHANTILLONS);
  if (brut < valeurMin) valeurMin = brut;
  if (brut > valeurMax) valeurMax = brut;

  float tension = (brut * TENSION_REF) / 1023.0;
  float angle = (brut * 360.0) / 1023.0;

  if (MODE_TRACEUR_SERIE) {
    Serial.print(F("Brut:"));
    Serial.print(brut);
    Serial.print(F(",Angle:"));
    Serial.println(angle, 1);
    return;
  }

  Serial.print(F("ADC: "));
  Serial.print(brut);
  Serial.print(F("/1023 | Tension: "));
  Serial.print(tension, 2);
  Serial.print(F(" V | Angle: "));
  Serial.print(angle, 1);
  Serial.print(F(" deg ("));
  Serial.print(secteurRelatif(angle));
  Serial.print(F(") | Plage vue: ["));
  Serial.print(valeurMin);
  Serial.print(F(".."));
  Serial.print(valeurMax);
  Serial.print(F("]"));

  // Diagnostic rapide de branchement
  if (brut == 0) {
    Serial.print(F("  [!] 0V : verifier fil Rouge (5V) et fil Bleu (A0)"));
  } else if (brut == 1023) {
    Serial.print(F("  [!] 5V : verifier fil Noir (GND) ou passage 360°/0°"));
  }

  Serial.println();
}
