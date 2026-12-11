# Instructions pour les agents IA — Projet Informatique HANSA 303

Ce fichier est partagé entre la copie locale (`~/Documents/IA/projets/projet-informatique-hansa/`) et le dépôt GitHub (`lpovtth/projet-informatique-hansa`) afin que tous les agents IA (Claude Code, Codex, OpenCode, Antigravity, Lumo Desktop) et membres du projet disposent exactement du même contexte.

## 1. Contexte et ressources du projet

- **Cadre** : Projet Sciences de l'Ingénieur 2e année (EIGSI, S3–S4, Promo 2030), partenariat **École de Voile de Fouras** — assistant numérique embarqué pour manœuvres sur voiliers **HANSA 303** (voile inclusive).
- **Documents de référence** :
  - `docs/CDC_Voile_Inclusive_Overleaf-1.pdf` : Cahier des charges complet (Partie Informatique).
  - `docs/Voile inclusive – Spécifications fonctionnelles (Informatique).pdf` : Diaporama des spécifications.
  - `docs/MATERIEL.md` : **Inventaire complet du matériel disponible** (Raspberry Pi 4, écrans Touch Display 2, ELEGOO Mega 2560, capteur d'angle 360° `TOPVR MRV24-360`, modules radio 433 MHz `HC-12`, Bluetooth `HC-05`, GPS `NEO-6M`, colonne LED 12–24V `HY-4W-J-Z`, relais 4 canaux, haut-parleur USB, batterie LiFePO4, convertisseur 12V→5V 3A).
  - `arduino/test_potentiometre/test_potentiometre.ino` : Programme de test rapide du potentiomètre `TOPVR MRV24-360` sur ELEGOO Mega 2560.

## 2. Règle obligatoire : symétrie GitHub ↔ local

Toute information suivie dans ce projet (code Python/Arduino, inventaire matériel `docs/MATERIEL.md`, documentation, `README.md`, `AGENTS.md`, `CLAUDE.md`) **doit rester strictement symétrique** entre le dossier local (`~/Documents/IA/projets/projet-informatique-hansa/`) et le dépôt GitHub (`https://github.com/lpovtth/projet-informatique-hansa`) :

1. **Avant toute modification** : récupérer l'état distant (`git pull --rebase`) afin d'intégrer les ajouts des camarades ou d'un autre agent IA.
2. **Après toute modification validée** (ajout de matériel, mise à jour de documentation, nouveau code) : commiter avec un message clair et pousser immédiatement (`git push`), sauf demande explicite contraire de l'utilisateur.
3. **Vérification** : contrôler avec `git status` qu'il ne reste ni dérive locale non poussée ni doublon désynchronisé.
4. **Exceptions volontaires (strictement locales)** : les chemins listés dans `.gitignore` — en particulier `planning/` — **ne doivent pas** être poussés sur GitHub tant que l'utilisateur ne le demande pas explicitement.

## 3. Conventions de code obligatoires (CDC §2.5)

- **POO obligatoire** et code découpé en 3 packages : `commun/`, `superviseur/`, `agent/` (interdit de tout regrouper dans un seul fichier).
- Classes en `PascalCase`, variables et méthodes en `snake_case`, attributs internes préfixés par `_`.
- En-tête docstring obligatoire en début de chaque fichier Python (numéro de groupe, numéro d'équipe, noms et prénoms des membres, rôle du fichier).
- Docstrings et annotations de type sur les classes et méthodes.
- Séparation stricte entre **logique métier**, **interfaces graphiques (PySide6)** et **communication**.
- Ne jamais confondre une mesure capteur indisponible (`None`) avec la valeur `0`.
- Tests unitaires avant intégration.
