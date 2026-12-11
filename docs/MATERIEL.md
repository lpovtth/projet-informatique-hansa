# Inventaire du matériel disponible — Projet HANSA 303 (Voile inclusive)

> **Base évolutive** : ce fichier recense l'intégralité du matériel identifié sur les photographies du 11/12/2026. D'autres composants ou capteurs pourront être ajoutés au fil du projet ; toute modification doit être reportée à l'identique en local et sur GitHub (voir [AGENTS.md](../AGENTS.md)).

---

## 1. Calcul, affichage et stockage

| Composant | Référence / Modèle | Qté observée | Caractéristiques principales | Rôle prévu (CDC) |
|---|---|---|---|---|
| **Raspberry Pi 4 Model B** *(en boîte)* | Raspberry Pi 4B — **2 Go RAM** | 1 | ARM64, Wi-Fi/BT, 2× USB 3.0, 2× USB 2.0, GPIO 40 broches, USB-C 5V/3A | Unité de calcul (**Superviseur** moniteur ou **Agent récepteur** HANSA) |
| **Raspberry Pi 4 en boîtier ventilé** | Boîtier **Joy-iT** (double emplacement ventilateur, alu/acrylique) | 1 | 2× USB 3.0 + 2× USB 2.0 + Ethernet visibles (RPi 4 déjà monté) | Seconde unité de calcul (**Superviseur** ou **Agent récepteur** HANSA) |
| **Écran tactile officiel 7"** | **Raspberry Pi Touch Display 2** (7" Portrait) | 2 | Écran tactile officiel DSI (orientation portrait native, configurable en paysage) | **IHM PySide6** du Moniteur et du Pratiquant |
| **Carte d'extension GPIO à borniers** | **52Pi Screw Terminal HAT** | 1 | Borniers à vis sans soudure pour les 40 broches GPIO du Raspberry Pi | Raccordement fiable (sans faux contacts) de la radio `HC-12`, relais ou périphériques sur RPi |
| **Cartes microSD** | **SanDisk Ultra microSDHC 32 Go** (UHS-I, Classe 10, 100 Mo/s) | 2 | Stockage système (Raspberry Pi OS + Python/PySide6) | Une carte par Raspberry Pi |
| **Câble vidéo / données** | **UGREEN** *(en sachet)* | 1 | Câble blindé (format exact micro-HDMI ou USB-C à confirmer) | Connexion écran externe / débogage PC |
| **Module / accessoire Waveshare** | Boîte **Waveshare** *(aperçue en arrière-plan)* | 1 | Référence exacte à préciser si intégré au montage | À préciser |

---

## 2. Microcontrôleur et capteurs

| Composant | Référence / Modèle | Qté observée | Caractéristiques & Brochage | Rôle prévu (CDC) |
|---|---|---|---|---|
| **Carte microcontrôleur** | **ELEGOO MEGA 2560 R3** *(compatible Arduino Mega 2560)* | 1 | 5V logique, 54 E/S numériques, **16 entrées analogiques (`A0`–`A15`)**, **4 ports UART matériels** (`Serial`, `Serial1` 18/19, `Serial2` 16/17, `Serial3` 14/15), I2C (`SDA 20` / `SCL 21`) | Carte embarquée **Arduino** sur HANSA (acquisition capteurs + pilotage actionneurs) |
| **Capteur d'angle 360° (potentiomètre effet Hall)** | **TOPVR® `MRV24-360`** *(lot `2605C`)* | 1 | Sans contact, rotation continue **360°** sans butée mécanique. **`VCC: 5V`**, **`OUT: 0–5V`**. Fils : **Rouge = +5V**, **Noir = GND**, **Bleu = OUT (analogique)** | **Girouette** — mesure de la direction relative du vent (`0°–360°`). Test prêt : [test_potentiometre.ino](../arduino/test_potentiometre/test_potentiometre.ino) |
| **Module GPS** | **u-blox `NEO-6M-0-001`** *(carte `GY-GPS6MV2`)* + antenne céramique externe (IPEX/u.FL) | 1 | Interface série UART (`VCC`, `RX`, `TX`, `GND`), 9600 bauds par défaut, trames NMEA | Géolocalisation / vitesse fond (optionnel — non imposé par le CDC mais disponible) |

---

## 3. Communication (Radio longue portée & Bluetooth local)

| Composant | Référence / Modèle | Qté observée | Caractéristiques & Brochage | Rôle prévu (CDC) |
|---|---|---|---|---|
| **Émetteur-récepteur radio ISM 433 MHz** | **`HC-12`** *(avec antennes hélicoïdales ressort)* | 2 | Bande **433 MHz** (433,4–473,0 MHz, 100 canaux), interface UART transparente (`VCC`, `GND`, `RXD`, `TXD`, `SET`), configurable par commandes AT, portée plusieurs centaines de mètres en champ libre | **Liaison radio Superviseur ↔ Agent récepteur** (Table d'échange 1) |
| **Module Bluetooth série** | **`HC-05`** *(6 broches avec bouton mode AT)* | 1 | Bluetooth Classic SPP (UART : `STATE`, `RXD`, `TXD`, `GND`, `VCC`, `EN`), antenne PCB intégrée | **Liaison locale Agent (RPi) ↔ Arduino** si l'option Bluetooth est retenue avec M. Liebe (Table d'échange 2) |

---

## 4. Restitution lumineuse et sonore (Accessibilité)

| Composant | Référence / Modèle | Qté observée | Caractéristiques & Brochage | Rôle prévu (CDC) |
|---|---|---|---|---|
| **Colonne lumineuse LED** | **`HY-4W-J-Z`** *(LED Warning Light)* | 1 | Alimentation **12–24V DC**, plusieurs étages lumineux colorés (orange/rouge, vert, bleu…) avec fils de commande par couleur | **Restitution lumineuse** haute visibilité pour pratiquants à déficience auditive (et renfort visuel) |
| **Module relais 4 canaux optocouplé** | **Keenso 4 canaux** *(réf. `X001VDB3AT`)* | 1 | 4 relais isolés par optocoupleurs (contacts 10A 250VAC / 30VDC, borniers à vis bleus) | Interface de puissance permettant à l'Arduino (ou au RPi) de commuter les étages **12V** de la colonne LED `HY-4W-J-Z` |
| **Haut-parleur USB** | **USB Speaker** *(For Notebook & PC)* | 1 | Enceinte compacte alimentée et pilotée en USB | **Restitution sonore / vocale** (voix/TTS, signaux sonores) sur le Raspberry Pi du HANSA pour déficience visuelle |

---

## 5. Alimentation embarquée et secteur

| Composant | Référence / Modèle | Qté observée | Caractéristiques principales | Rôle prévu (CDC) |
|---|---|---|---|---|
| **Batterie embarquée** | **EverExceed LiFePO4** *(Built-in BMS)* | 1 | Lithium Fer Phosphate (>3000 cycles, BMS intégré, format remplacement batterie plomb — tension nominale 12V à confirmer sur l'étiquette de la batterie) | Alimentation autonome sur le voilier (colonne LED 12V + convertisseur 5V vers RPi/Arduino) |
| **Convertisseur DC-DC abaisseur (Buck)** | **GRELUMA `U1205-03`** *(Modèle `ZL559LUM`, réf. `X001QCPGC1`)* | 1 | **15 W**, entrée **`12V (8–22V DC)`**, sortie **`5V 3A MAX`** | Alimentation stable **5V / 3A** du Raspberry Pi 4 (et/ou Arduino) depuis la batterie LiFePO4 12V |
| **Alimentation secteur Raspberry Pi** | **Raspberry Pi 15W USB-C Power Supply (EU)** | 1 | 5V / 3A officiel, fiche européenne | Développement, tests en salle et banc d'essai |
| **Câble USB-C avec interrupteur** | Rallonge USB-C mâle/femelle à bouton M/A | 1 | Interrupteur en ligne | Mise sous/hors tension rapide du Raspberry Pi en banc d'essai *(toujours éteindre l'OS avant de couper)* |

---

## 6. Points d'attention électriques importants

1. **Capteur d'angle `TOPVR MRV24-360` (effet Hall)** :
   - Alimentation **5V** obligatoire (`Rouge = +5V`, `Noir = GND`, `Bleu = OUT 0–5V`).
   - **Ne jamais inverser `+5V` et `GND`** (risque de destruction du capteur magnétique).
   - Ne pas brancher la sortie `0–5V` directement sur un GPIO 3,3V du Raspberry Pi : lire la tension sur une entrée analogique de l'Arduino (`A0`–`A15`).
2. **Module Bluetooth `HC-05`** :
   - Alimentation `VCC` en 5V (régulateur interne 3,3V sur la carte porteuse), mais la broche **`RXD` attend du 3,3V** : prévoir un **pont diviseur de tension** (ex. `1 kΩ` / `2 kΩ`) entre le `TX` 5V de l'ELEGOO Mega 2560 et le `RXD` du `HC-05`.
3. **Modules radio `HC-12`** :
   - Souder l'antenne ressort fournie avant d'émettre.
   - Alimentation `3,2V–5,5V` (prévoir un condensateur de découplage `100 µF` près de `VCC/GND` si alimenté à pleine puissance d'émission).
   - Sur **ELEGOO Mega 2560**, utiliser un port UART matériel (`Serial1`, `Serial2` ou `Serial3`) plutôt que `SoftwareSerial` (plus fiable et sans conflit d'interruptions).
4. **Colonne LED `HY-4W-J-Z` (12–24V DC)** :
   - Ne jamais la brancher directement sur les broches 5V/3,3V d'un Arduino ou d'un Raspberry Pi : passer impérativement par le **module relais 4 canaux optocouplé** alimenté côté puissance par la batterie **12V LiFePO4**.
5. **Alimentation Raspberry Pi 4 sur batterie** :
   - Le convertisseur Buck **GRELUMA 12V → 5V / 3A** fournit 15 W, adapté à un Raspberry Pi 4 + écran tactile ; vérifier la tension en charge (ne pas descendre sous 4,8V pour éviter les alertes *undervoltage*).

---

## 7. Éléments à compléter / confirmer

- [ ] Capacité (Ah) et tension exacte (12,8V ?) de la batterie **EverExceed LiFePO4** + chargeur dédié.
- [ ] Référence exacte du boîtier / module **Waveshare** aperçu en arrière-plan.
- [ ] Type exact du câble **UGREEN** (micro-HDMI ↔ HDMI ou USB-C).
- [ ] Nombre final de bateaux HANSA équipés (un seul kit Arduino/HC-05/colonne LED photographié pour l'instant, mais 2 Raspberry Pi 4 + 2 écrans + 2 `HC-12` pour la paire Superviseur ↔ 1 HANSA).
- [ ] Composants supplémentaires ajoutés en cours de semestre (résistances pont diviseur, boîtiers étanches IP65/IP67, câblage marin, fusibles, etc.).
