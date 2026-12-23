# Olaf — Journal des expériences

## 23 décembre 2026 — Filtre passe-bas, V0

**En attente de validation physique explicite par Pierre.**

[Sketch](poc/Snowman_05_TestBasses_V0/Snowman_05_TestBasses_V0.ino) · [Archive Arduino](poc/Snowman_05_TestBasses_V0.zip)

### Protocole

- Arduino Nano ATmega328P, cœur Arduino AVR 1.8.8. V0 compilée, téléversée et vérifiée sur COM3. Aucun changement de programme entre les captures.
- A0 reçoit le signal du MAX4466 et A1 la sortie du filtre RC. Lectures alternées sur 40 ms. Chaque ligne à 115200 bauds contient les deux amplitudes crête-à-crête en points ADC, séparées par une tabulation.
- Aucune commande de LED, aucun PWM, DSP, lissage, étalonnage ni compensation.
- Silence puis sinus de 100, 500 et 1 500 Hz sur smartphone, sans Echo Dot. Conserver la distance, l’orientation, le volume et le gain du micro. Après chaque changement de fréquence, attendre la stabilisation avant la capture.
- 125 fenêtres par capture (environ 5 s). Les liens du tableau donnent les données série dans leur ordre d’arrivée, avec un en-tête ajouté au fichier.
- Analyse hors carte. Pour chaque voie, le tableau donne la médiane et les extrêmes. Le rapport est la médiane des quotients A1/A0 calculés fenêtre par fenêtre pour A0 non nul. Plus il est faible, plus le signal filtré est atténué par rapport au signal brut. Au silence, ce rapport décrit le bruit de fond.

### Mesures

| Capture | A0 médiane [min–max] | A1 médiane [min–max] | A1/A0 médian |
|---|---:|---:|---:|
| [Silence 1](poc/Snowman_05_TestBasses_V0-silence.tsv) | 90 [65–680] | 93 [62–723] | 1,000 |
| [Silence 2](poc/Snowman_05_TestBasses_V0-silence-2.tsv) | 89 [70–125] | 91 [72–121] | 0,991 |
| [100 Hz](poc/Snowman_05_TestBasses_V0-100Hz.tsv) | 96 [82–161] | 96 [81–123] | 1,000 |
| [500 Hz](poc/Snowman_05_TestBasses_V0-500Hz.tsv) | 359 [336–411] | 358 [338–421] | 0,997 |

### Observations

- Silence 1. Deux séries de pointes simultanées sur les deux voies, notamment en fin de capture. Leur origine est indéterminée.
- Silence 2. Les médianes sont proches de la première capture. Les grandes pointes ne se reproduisent pas. A0 reste entre 70 et 125 et A1 entre 72 et 121. Pierre a explicitement accepté cette seconde capture comme référence de silence.
- 100 Hz. A0 passe de 89 à 96 points en médiane. Une seule fenêtre sur 125 dépasse le maximum de 125 points du silence de référence sur A0. Le signal se distingue peu du bruit de fond. Le rapport de 1,000 ne permet pas de quantifier de façon fiable la transmission à 100 Hz.
- 500 Hz. Le minimum de 336 points sur A0 dépasse le maximum du silence de référence. Le rapport médian de 0,997 indique des amplitudes presque identiques. Les 10ᵉ et 90ᵉ centiles du rapport sont 0,967 et 1,035. Aucune atténuation nette ne ressort de cette capture.
