# Projet informatique Hansa

Dépôt collaboratif pour le **projet Sciences de l'Ingénieur (2e année EIGSI)** — *Voile inclusive : assistant numérique embarqué pour les manœuvres sur HANSA 303*, en partenariat avec l'École de Voile de Fouras.

## Contenu du dépôt

### Documentation (`docs/`)
- [MATERIEL.md](docs/MATERIEL.md) — Inventaire détaillé du matériel disponible (Raspberry Pi 4, écrans tactiles, ELEGOO Mega 2560, capteur d'angle 360° `TOPVR MRV24-360`, radio `HC-12`, Bluetooth `HC-05`, GPS `NEO-6M`, colonne LED `HY-4W-J-Z`, relais, audio, alimentation) et points d'attention électriques.
- [CDC_Voile_Inclusive_Overleaf-1.pdf](docs/CDC_Voile_Inclusive_Overleaf-1.pdf) — Cahier des charges complet (Partie Informatique).
- [Voile inclusive – Spécifications fonctionnelles (Informatique).pdf](docs/Voile%20inclusive%20%E2%80%93%20Sp%C3%A9cifications%20fonctionnelles%20(Informatique).pdf) — Présentation synthétique des spécifications.

### Tests embarqués (`arduino/`)
- [test_potentiometre.ino](arduino/test_potentiometre/test_potentiometre.ino) — Programme Arduino (ELEGOO Mega 2560 R3) pour tester le capteur d'angle magnétique 360° `TOPVR MRV24-360` sur le Moniteur / Traceur Série (`115200` bauds).

### Contexte & règles de collaboration
- [AGENTS.md](AGENTS.md) / [CLAUDE.md](CLAUDE.md) — Contexte partagé pour les agents IA, conventions de code du CDC (§2.5) et **règle de symétrie GitHub ↔ local**.
