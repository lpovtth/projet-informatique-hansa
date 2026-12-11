# Projet informatique Hansa

Dépôt collaboratif pour le **projet Sciences de l'Ingénieur (2e année EIGSI)** — *Voile inclusive : assistant numérique embarqué pour les manœuvres sur HANSA 303*, en partenariat avec l'École de Voile de Fouras.

## Documents (`docs/`)

- [MATERIEL.md](docs/MATERIEL.md) — Inventaire détaillé du matériel disponible (Raspberry Pi 4, écrans tactiles, ELEGOO Mega 2560, capteur d'angle 360° `TOPVR MRV24-360`, radio `HC-12`, Bluetooth `HC-05`, GPS `NEO-6M`, colonne LED `HY-4W-J-Z`, relais, audio, alimentation) et points d'attention électriques.
- [CDC_Voile_Inclusive_Overleaf-1.pdf](docs/CDC_Voile_Inclusive_Overleaf-1.pdf) — Cahier des charges complet (Partie Informatique).
- [Voile inclusive – Spécifications fonctionnelles (Informatique).pdf](docs/Voile%20inclusive%20%E2%80%93%20Sp%C3%A9cifications%20fonctionnelles%20(Informatique).pdf) — Présentation synthétique des spécifications.

## Code (`girouette/`)

- [girouette_arduino.ino](girouette/girouette_arduino/girouette_arduino.ino) — Programme Arduino autonome du groupe Girouette : lecture du capteur d'angle 360° `TOPVR MRV24-360` (`A0`), remise à zéro depuis le Moniteur Série (`z`/`0`, `r`) et découpage en 8 secteurs nautiques (`9600` bauds).
