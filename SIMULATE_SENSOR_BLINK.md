# simulate_sensor_blink — Usage rapide ⚡

Petit guide pour utiliser le script `simulate_sensor_blink.py` qui simule un capteur et affiche des alertes/clignotements sans modifier la topologie, le relay ou la gateway.

## Objectif
- Simuler uniquement le comportement d'un capteur (valeurs, inactif `"X"`, alertes) et visualiser le clignotement via `mark(1)/mark(0)`.
- Ne toucher à **aucune** configuration réseau ou hardware.

## Options (CLI)
- `--sensor`, `-s <id>`
  - Id du capteur à simuler (défaut : `1`).
- `--threshold`, `-t <valeur>`
  - Seuil d'alerte numérique (défaut : `380`).
- `--iterations`, `-n <n>`
  - Nombre d'étapes de simulation (défaut : `5`).
- `--sequence <v1> <v2> ...`
  - Séquence de valeurs simulées (ex. `--sequence 300 400 600 X 700`). Utiliser `X` pour indiquer que le capteur est inactif.
- `--interval <sec>`
  - Pause (en secondes) entre chaque étape (défaut : `0.5`). Utile pour accélérer ou ralentir la simulation.
- `--no-gateway`
  - Supprime complètement toute sortie ou écriture liée à la gateway (ne **pas** écrire ni afficher quoi que ce soit lié à la gateway).
- `--log`
  - Active l'enregistrement dans un fichier horodaté sous `logs/sensor_<id>_<timestamp>.log` (contient INFO / WARNING pour les alertes).

## Comportement important
- Les alertes sont affichées dans la console avec `!!! ALERT !!!` et génèrent un clignotement simulé via `mark(1)` / `mark(0)`.
- Quand `--no-gateway` est activé : aucune impression ni écriture spécifique à la gateway n’est réalisée (mais les alertes restent visibles et **sont** journalisées si `--log` est actif).
- Aucune modification de la topologie, des relais ou de la gateway n'est effectuée par ce script.

## Exemples
- Exécution par défaut :
```bash
python simulate_sensor_blink.py
```

- Exécution contrôlée (capteur 1, seuil 380, 5 étapes, séquence donnée) :
```bash
python simulate_sensor_blink.py --sensor 1 --threshold 380 --iterations 5 --sequence 300 400 600 X 700
```

- Exécution rapide sans sorties gateway mais avec log :
```bash
python simulate_sensor_blink.py --no-gateway --log --interval 0.01
```

## Tests
- Les tests unitaires sont fournis dans `tests/test_simulate_sensor_blink.py` et couvrent :
  - suppression gateway (`--no-gateway`),
  - clignotement (`mark`),
  - génération de logs et comportement CLI (`--sequence`, `--interval`).

Pour exécuter les tests (venv activé) :
```powershell
pytest -q
# ou using helper
.\run_tests.ps1
```

---
Si vous voulez que j'ajoute cette section au `README.md` principal au lieu d'un fichier séparé, je peux le faire.