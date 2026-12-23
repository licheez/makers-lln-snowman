# Olaf — Journal des expériences

## 23 décembre 2026 — Filtre passe-bas, V0

**Mission 1 validée par Pierre le 23 décembre 2026.** La fréquence de coupure réelle reste à déterminer.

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
| [1 500 Hz](poc/Snowman_05_TestBasses_V0-1500Hz.tsv) | 80 [69–101] | 79 [66–100] | 1,000 |
| [500 Hz · reprise](poc/Snowman_05_TestBasses_V0-500Hz-2.tsv) | 277 [257–375] | 276 [253–358] | 0,992 |

### Observations

- Silence 1. Deux séries de pointes simultanées sur les deux voies, notamment en fin de capture. Leur origine est indéterminée.
- Silence 2. Les médianes sont proches de la première capture. Les grandes pointes ne se reproduisent pas. A0 reste entre 70 et 125 et A1 entre 72 et 121. Pierre a explicitement accepté cette seconde capture comme référence de silence.
- 100 Hz. A0 passe de 89 à 96 points en médiane. Une seule fenêtre sur 125 dépasse le maximum de 125 points du silence de référence sur A0. Le signal se distingue peu du bruit de fond. Le rapport de 1,000 ne permet pas de quantifier de façon fiable la transmission à 100 Hz.
- 500 Hz. Le minimum de 336 points sur A0 dépasse le maximum du silence de référence. Le rapport médian de 0,997 indique des amplitudes presque identiques. Les 10ᵉ et 90ᵉ centiles du rapport sont 0,967 et 1,035. Aucune atténuation nette ne ressort de cette capture.
- 1 500 Hz. Même le maximum de 101 points sur A0 reste dans la plage du silence de référence. La mesure ne permet pas de distinguer le sinus du bruit de fond sur l’entrée du filtre. On ne peut donc pas attribuer le faible niveau de A1 au filtre.
- 500 Hz, reprise. Pierre a signalé qu’une entrée dans la boutique avait pu perturber le premier essai à 500 Hz. On conserve les deux captures. Les médianes de A0 et A1 diminuent chacune d’environ 23 % sans que l’on puisse en attribuer la cause. Le rapport médian passe de 0,997 à 0,992. Les 10ᵉ et 90ᵉ centiles de la reprise sont 0,951 et 1,040.

### Bilan provisoire

Les deux captures à 500 Hz montrent des amplitudes voisines sur A0 et A1. À 100 et 1 500 Hz, le signal brut se distingue trop peu du bruit de fond pour établir une courbe d’atténuation. Cette campagne ne démontre pas l’atténuation progressive attendue et ne permet pas de conclure à une panne du filtre. Seule la référence de silence a été acceptée par Pierre.

### Campagne 2 — Condensateur relié à GND

Pierre a constaté que le condensateur de la première campagne n’était pas relié à la masse. Cela peut expliquer les amplitudes voisines sur A0 et A1. Les captures précédentes sont conservées pour documenter ce montage et ne servent pas à évaluer le filtre corrigé.

Pierre a confirmé avoir relié le condensateur à la masse commune. Seul ce branchement change sur le circuit. Même programme V0, même fenêtre de 40 ms et même protocole. La campagne reprend avec une nouvelle référence de silence.

Pierre a confirmé l’arrêt des ventilateurs du chauffage avant cette nouvelle référence sur COM3. La comparaison entre campagnes ne permet donc pas d’isoler l’effet du câblage de celui de l’environnement sonore. Au silence, la médiane de A0 reste proche de la référence précédente (91 contre 89), tandis que celle de A1 passe de 91 à 73. A1 est inférieure à A0 dans les 125 fenêtres. Ce constat concerne le bruit de fond. Pierre a accepté cette référence de silence pour la deuxième campagne.

Pierre a signalé une notification de l’iPhone pendant la première prise à 100 Hz. Cette prise est conservée à titre documentaire. À 100 Hz, 9 fenêtres sur 125 dépassent le maximum du silence sur A0 pendant la première prise et 22 pendant la reprise. Le rapport mesuré reste difficile à interpréter car le bruit de fond contribue à l’amplitude crête-à-crête.


| Capture | A0 médiane [min–max] | A1 médiane [min–max] | A1/A0 médian |
|---|---:|---:|---:|
| [Silence](poc/Snowman_05_TestBasses_V0-c2-silence.tsv) | 91 [75–114] | 73 [64–92] | 0,819 |
| [100 Hz · prise 1](poc/Snowman_05_TestBasses_V0-c2-100Hz.tsv) | 98 [86–127] | 84 [73–95] | 0,850 |
| [500 Hz · prise 1](poc/Snowman_05_TestBasses_V0-c2-500Hz.tsv) | 95 [73–116] | 76 [63–92] | 0,794 |
| [100 Hz · reprise](poc/Snowman_05_TestBasses_V0-c2-100Hz-2.tsv) | 95 [82–136] | 81 [72–108] | 0,849 |
| [500 Hz · reprise](poc/Snowman_05_TestBasses_V0-c2-500Hz-2.tsv) | 219 [204–291] | 154 [146–196] | 0,701 |
| [1 500 Hz](poc/Snowman_05_TestBasses_V0-c2-1500Hz.tsv) | 456 [344–516] | 157 [129–187] | 0,343 |

#### Bilan de la deuxième campagne

- À 100 Hz, on retient la reprise après la notification. Les médianes de A0 au silence et à 100 Hz sont proches (91 et 95). Le rapport de 0,849 ne permet pas de quantifier précisément la transmission du sinus.
- À 500 Hz, la première prise reste proche du silence. On retient la reprise avec sinus audible et stable. Le minimum de A0 (204) dépasse alors le maximum au silence (114). Le rapport médian de 0,701 correspond à une baisse de 29,9 % de l’amplitude crête-à-crête par rapport à A0.
- À 1 500 Hz, le minimum de A0 est de 344. Le rapport médian de 0,343 correspond à une baisse de 65,7 %. Les amplitudes médianes sur A1 sont voisines à 500 et 1 500 Hz (154 et 157), alors que celles sur A0 passent de 219 à 456.
- Les rapports observés à 1 500 Hz (0,295 à 0,407) sont tous inférieurs à ceux de la reprise à 500 Hz (0,642 à 0,784). Cette atténuation plus forte à 1 500 Hz est cohérente avec un filtre passe-bas. Le point à 100 Hz reste incertain. À ce stade, Pierre avait uniquement accepté la référence de silence.

#### Comparaison avec le filtre RC idéal

Pierre confirme le câblage et les valeurs indiquées sur les composants. La résistance de 4,7 kΩ relie A0 à A1 et le condensateur de 100 nF relie A1 à GND.

La constante de temps vaut RC = 470 µs. La fréquence de coupure nominale vaut fc = 1/(2πRC) ≈ 338,6 Hz. À cette fréquence, le filtre idéal transmet 70,7 % de l’amplitude d’un sinus (−3 dB environ).

Pour un sinus pur en régime établi, le rapport d’amplitude théorique vaut 1/√(1 + (f/fc)²). On le compare aux médianes des rapports crête-à-crête A1/A0 des reprises à 100 et 500 Hz et de la capture à 1 500 Hz.

| Fréquence | Amplitude transmise en théorie | Rapport observé | Écart en points de pourcentage |
|---|---:|---:|---:|
| 100 Hz | 95,9 % | 84,9 % | −11,0 |
| 500 Hz | 56,1 % | 70,1 % | +14,0 |
| 1 500 Hz | 22,0 % | 34,3 % | +12,3 |

À 500 et 1 500 Hz, le rapport observé dépasse la prévision idéale. V0 mesure les extrêmes du signal complet, bruit compris. À 100 Hz, A0 reste trop proche du silence pour isoler la contribution du sinus. Ces mesures montrent une atténuation croissante entre 500 et 1 500 Hz, mais ne permettent pas de déterminer la coupure réelle ni d’attribuer les écarts à un composant.

Prochain essai proposé avec V0 inchangée et le même banc, en faisant varier uniquement la fréquence à 340 Hz. Vérifier que A0 se distingue nettement du silence avant d’interpréter le rapport attendu de 70,6 %.

#### Mesure à 340 Hz près de la coupure nominale

V0 inchangée, 125 fenêtres de 40 ms sur COM3 après confirmation de la stabilité du sinus par Pierre.

| Capture | A0 médiane [min–max] | A1 médiane [min–max] | A1/A0 médian |
|---|---:|---:|---:|
| [340 Hz](poc/Snowman_05_TestBasses_V0-c2-340Hz.tsv) | 166 [152–214] | 136 [123–166] | 0,818 |

Le minimum sur A0 (152) dépasse le maximum de la référence de silence (114). Le rapport médian vaut 81,8 % (−1,74 dB), contre 70,6 % en théorie. L’écart de +11,3 points est calculé avant arrondi. Même le rapport minimal (74,7 %) dépasse la prévision idéale.

La transmission observée décroît de 81,8 % à 340 Hz à 70,1 % à 500 Hz puis 34,3 % à 1 500 Hz. La mesure à 500 Hz est la plus proche du seuil de −3 dB. V0 inclut le bruit dans les amplitudes crête-à-crête. Ces résultats ne suffisent donc pas à établir la fréquence de coupure réelle.

#### Mesure à 1 000 Hz

Pierre a confirmé la stabilité du sinus. V0 inchangée, 125 fenêtres de 40 ms sur COM3.

| Capture | A0 médiane [min–max] | A1 médiane [min–max] | A1/A0 médian |
|---|---:|---:|---:|
| [1 000 Hz](poc/Snowman_05_TestBasses_V0-c2-1000Hz.tsv) | 408 [386–514] | 184 [172–220] | 0,448 |

Le minimum sur A0 (386) dépasse nettement le maximum au silence (114). Le rapport médian A1/A0 est de 44,8 % (−6,98 dB), soit une réduction d’amplitude de 55,2 %. Le modèle RC idéal prévoit 32,1 % de transmission. L’écart atteint +12,7 points de pourcentage.

Les 125 rapports à 1 000 Hz (40,7 à 49,9 %) se situent tous sous le minimum de la reprise à 500 Hz (64,2 %). Sur ces 125 rapports, 124 dépassent le maximum à 1 500 Hz (40,70 %). Seul le minimum à 1 000 Hz (40,67 %) se trouve dans la plage mesurée à 1 500 Hz. La transmission médiane décroît de 81,8 % à 340 Hz à 70,1 % à 500 Hz, 44,8 % à 1 000 Hz et 34,3 % à 1 500 Hz. Le point à 100 Hz reste incertain et la coupure réelle reste à déterminer.

### Validation officielle de la mission 1

Le 23 décembre 2026, Pierre a confirmé sa décision après les essais physiques avec V0 et le condensateur relié à la masse.

> Je valide officiellement le fonctionnement du filtre passe-bas pour la mission 1.

La validation porte sur l’atténuation progressive du signal par rapport à A0. La transmission médiane passe de 81,8 % à 340 Hz à 34,3 % à 1 500 Hz.

**Réserve sur la fréquence de coupure.** Les valeurs nominales de 4,7 kΩ et 100 nF donnent une coupure théorique de 338,6 Hz. À 500 Hz, le rapport de 70,1 % est proche du seuil de −3 dB. Cette proximité ne suffit pas à fixer la coupure réelle à 500 Hz. V0 mesure les amplitudes crête-à-crête bruit compris, et le signal à 100 Hz reste trop proche du bruit de fond pour conclure à cette fréquence.

## 23 décembre 2026 — Mission 2 — Filtre passe-haut, V0

**Mission 2 validée par Pierre le 23 décembre 2026.** Pierre a également accepté la référence de silence.

[Sketch](poc/Snowman_06_TestAigus_V0/Snowman_06_TestAigus_V0.ino) · [Archive Arduino](poc/Snowman_06_TestAigus_V0.zip)

### Montage et acquisition

Pierre a confirmé le câblage. Un condensateur de 10 nF relie la sortie du MAX4466 (A0) à A2. Une résistance de 20 kΩ relie A2 au 3,3 V pour polariser le signal. La référence du convertisseur reste celle par défaut. La coupure théorique vaut 1/(2πRC) ≈ 795,8 Hz.

Compilation, téléversement et vérification sur le Nano ATmega328P via COM3. V0 alterne les lectures A0 et A2 pendant 40 ms et envoie uniquement les deux amplitudes crête-à-crête en points ADC, séparées par une tabulation, à 115200 bauds. Aucune commande de LED ni traitement supplémentaire.

### Mesures

Silence mesuré avec le générateur coupé et les ventilateurs du chauffage arrêtés. Chaque capture comprend 125 fenêtres (environ 5 s). Chaque fichier conserve les paires dans leur ordre d’arrivée avec un en-tête ajouté. Le rapport est la médiane des quotients A2/A0 par fenêtre.

| Capture | A0 médiane [min–max] | A2 médiane [min–max] | A2/A0 médian |
|---|---:|---:|---:|
| [Silence](poc/Snowman_06_TestAigus_V0-silence.tsv) | 79 [66–106] | 40 [25–51] | 0,506 |
| [100 Hz](poc/Snowman_06_TestAigus_V0-100Hz.tsv) | 101 [88–136] | 35 [23–99] | 0,351 |
| [340 Hz](poc/Snowman_06_TestAigus_V0-340Hz.tsv) | 202 [189–249] | 71 [62–111] | 0,347 |
| [500 Hz](poc/Snowman_06_TestAigus_V0-500Hz.tsv) | 260 [243–327] | 116 [107–148] | 0,451 |
| [800 Hz](poc/Snowman_06_TestAigus_V0-800Hz.tsv) | 327 [307–432] | 186 [178–238] | 0,571 |
| [1 000 Hz](poc/Snowman_06_TestAigus_V0-1000Hz.tsv) | 481 [454–586] | 325 [311–400] | 0,674 |
| [1 500 Hz](poc/Snowman_06_TestAigus_V0-1500Hz.tsv) | 860 [698–982] | 679 [594–718] | 0,786 |
| [1 500 Hz · −2 crans](poc/Snowman_06_TestAigus_V0-1500Hz-volume-2.tsv) | 574 [500–622] | 465 [447–491] | 0,816 |

Au silence, l’amplitude sur A2 reste inférieure à celle sur A0 dans les 125 fenêtres. Le rapport de 0,506 décrit le bruit de fond. Il ne permet pas de déduire la transmission à une fréquence donnée.

À 100 Hz, Pierre a confirmé la stabilité du sinus avant la capture sur COM3. La médiane de A0 passe de 79 à 101 points. Sur 125 fenêtres, 45 dépassent le maximum du silence sur A0 (106 points). Sur A2, seules 3 fenêtres dépassent le maximum du silence (51 points), avec des valeurs de 99, 88 et 81 points. Toutes les fenêtres sont conservées.

Le rapport médian A2/A0 de 35,1 % inclut le bruit. La médiane de A2 (35 points) reste dans la plage du silence. Cette capture ne permet donc pas de vérifier la transmission théorique de 12,5 % à 100 Hz.

À 340 Hz, les 125 fenêtres capturées sur COM3 après stabilisation du sinus dépassent les maxima du silence sur les deux voies. Les minima sont de 189 points sur A0 et 62 sur A2, contre des maxima au silence de 106 et 51 points. Le rapport médian A2/A0 de 34,7 % est inférieur de 4,6 points de pourcentage aux 39,3 % théoriques. La proximité avec le rapport à 100 Hz ne permet pas de conclure à une transmission identique, car le bruit de fond limite la mesure à 100 Hz.

À 500 Hz, les 125 fenêtres dépassent les maxima du silence sur les deux voies. Le rapport médian A2/A0 passe de 34,7 % à 340 Hz à 45,1 % à 500 Hz. Cette hausse de 10,4 points est cohérente avec un filtre passe-haut. La transmission observée reste inférieure de 8,1 points aux 53,2 % prévus par le modèle RC idéal.

À 800 Hz, près de la coupure nominale de 795,8 Hz, le rapport médian A2/A0 atteint 57,1 % (−4,87 dB), soit 12,0 points de plus qu’à 500 Hz. Le modèle RC idéal prévoit 70,9 %, soit un écart de 13,8 points. Les 125 rapports observés vont de 52,2 % à 70,0 %. Cette capture confirme la hausse de transmission entre 500 et 800 Hz, mais ne permet pas de fixer la fréquence de coupure réelle.

À 1 000 Hz, le rapport médian A2/A0 atteint 67,4 % (−3,43 dB), soit une hausse de 10,3 points par rapport à 800 Hz. L’écart avec les 78,2 % prévus par le modèle RC idéal est de 10,9 points avant arrondi. Le rapport médian reste inférieur au seuil théorique de 70,7 %. Cette mesure ne suffit pas à déterminer la fréquence de coupure réelle.

À 1 500 Hz, le rapport médian A2/A0 atteint 78,6 % (−2,09 dB), contre 88,3 % pour le modèle RC idéal. Les médianes observées augmentent à chaque étape de 340 à 1 500 Hz. Cette évolution est cohérente avec un filtre passe-haut. La mesure à 100 Hz reste limitée par le bruit de fond.

**Écrêtage possible sur A2.** Pour un sinus centré à 3,3 V et une référence ADC de 5 V, la marge positive de 1,7 V limite l’amplitude symétrique à 3,4 V crête-à-crête, soit environ 696 points. Sur A2, 33 fenêtres sur 125 dépassent 696 points. Ces tensions sont nominales et V0 transmet uniquement les différences entre les extrêmes. On ne peut donc pas confirmer un écrêtage. Pour vérifier l’influence du niveau sonore, on propose de reprendre 1 500 Hz en réduisant uniquement le volume du smartphone. La fréquence de coupure réelle reste indéterminée.

**Contrôle à 1 500 Hz, volume réduit de deux crans.** Pierre a diminué uniquement le volume de l’iPhone. V0 reste inchangée. Sur 125 nouvelles fenêtres, le maximum de A2 passe de 718 à 491 points. Aucune fenêtre ne dépasse 696 points, contre 33 au volume initial. Le rapport médian A2/A0 passe de 78,6 % à 81,6 %, soit une hausse de 3,0 points.

Cette reprise laisse davantage de marge sur A2. La variation du rapport ne prouve pas que le signal initial était écrêté. V0 ne fournit pas les valeurs absolues des crêtes. On conserve la première capture pour la comparaison à volume constant et la reprise comme contrôle séparé. La fréquence de coupure réelle reste indéterminée.

### Validation officielle de la mission 2

Le 23 décembre 2026, Pierre a confirmé sa décision après les essais physiques avec V0.

> Je valide officiellement le fonctionnement du filtre passe-haut pour la mission 2.

À volume constant, la transmission médiane A2/A0 augmente à chaque fréquence testée entre 340 Hz (34,7 %) et 1 500 Hz (78,6 %).

La validation conserve trois réserves.

1. **Fréquence de coupure.** La valeur de 795,8 Hz est théorique. La fréquence de coupure réelle reste à déterminer.
2. **Mesure à 100 Hz.** Le signal sur A2 reste trop proche du bruit de fond pour quantifier de façon fiable la transmission du sinus.
3. **Saturation possible à fort volume.** À 1 500 Hz, 33 fenêtres sur 125 dépassent le seuil indicatif de 696 points sur A2 au volume initial, contre aucune après une baisse de deux crans. Les amplitudes crête-à-crête seules ne permettent pas de confirmer un écrêtage.

## 23 décembre 2026 — Mission 3 — Étape 3.1 — Contrôle de l’écrêtage, V0

**Étape 3.1 validée par Pierre le 23 décembre 2026 au réglage de −2 crans.**

[Sketch](poc/Snowman_05_TestMediums_V0/Snowman_05_TestMediums_V0.ino) · [Archive Arduino](poc/Snowman_05_TestMediums_V0.zip)

### Protocole

Le contrôle porte uniquement sur A0 (MAX4466) et A2 (passe-haut). La mission 2 avait signalé un risque à 1 500 Hz sans enregistrer les valeurs absolues des crêtes. On reprend ce sinus et le volume initial de la mission 2 comme repère. Après le silence, seul le volume de l’iPhone varie. Ventilateurs arrêtés, position et gain du microphone inchangés.

V0 compilée et téléversée avec vérification sur le Nano ATmega328P. Les lectures alternent sur 40 ms. Chaque ligne sur COM3 à 115200 bauds donne le minimum, le maximum et la moyenne arithmétique de A0 puis de A2, en points ADC. Aucun coefficient de compensation, aucun calcul des médiums et aucune commande de LED.

### Mesures

Chaque fichier contient 125 fenêtres avec un en-tête ajouté. Le tableau donne les extrêmes de la capture et la moyenne des 125 moyennes de fenêtre. La marge haute vaut 1023 moins le maximum. Le minimum donne la marge basse. Les deux dernières colonnes comptent les fenêtres qui atteignent chaque limite du convertisseur.

| Capture | Voie | Min | Moyenne | Max | Marge haute | À 0 | À 1023 |
|---|---|---:|---:|---:|---:|---:|---:|
| [Silence](poc/Snowman_05_TestMediums_V0-silence.tsv) | A0 | 456 | 513,88 | 574 | 449 | 0 | 0 |
| [Silence](poc/Snowman_05_TestMediums_V0-silence.tsv) | A2 | 673 | 707,75 | 737 | 286 | 0 | 0 |
| [1 500 Hz · −2 crans](poc/Snowman_05_TestMediums_V0-1500Hz-minus2.tsv) | A0 | 196 | 514,16 | 829 | 194 | 0 | 0 |
| [1 500 Hz · −2 crans](poc/Snowman_05_TestMediums_V0-1500Hz-minus2.tsv) | A2 | 451 | 707,46 | 963 | 60 | 0 | 0 |
| [1 500 Hz · −1 cran](poc/Snowman_05_TestMediums_V0-1500Hz-minus1.tsv) | A0 | 81 | 514,27 | 927 | 96 | 0 | 0 |
| [1 500 Hz · −1 cran](poc/Snowman_05_TestMediums_V0-1500Hz-minus1.tsv) | A2 | 375 | 707,37 | 1023 | 0 | 0 | 4 |
| [1 500 Hz · −2 crans · reprise non concluante](poc/Snowman_05_TestMediums_V0-1500Hz-minus2-repeat.tsv) | A0 | 456 | 513,92 | 572 | 451 | 0 | 0 |
| [1 500 Hz · −2 crans · reprise non concluante](poc/Snowman_05_TestMediums_V0-1500Hz-minus2-repeat.tsv) | A2 | 669 | 707,71 | 736 | 287 | 0 | 0 |
| [1 500 Hz · −2 crans · seconde reprise](poc/Snowman_05_TestMediums_V0-1500Hz-minus2-repeat2.tsv) | A0 | 263 | 514,12 | 764 | 259 | 0 | 0 |
| [1 500 Hz · −2 crans · seconde reprise](poc/Snowman_05_TestMediums_V0-1500Hz-minus2-repeat2.tsv) | A2 | 510 | 707,46 | 910 | 113 | 0 | 0 |

### Observations et réserves

- Au silence, A0 est centré à 513,88 points et A2 à 707,75. La marge au-dessus de la moyenne de A2 est donc de 315,25 points. On utilise les limites absolues de chaque voie sans corriger la polarisation.
- À −2 crans, A2 atteint 963 points lors de la première prise et 910 lors de la seconde reprise avec sinus audible. Les marges hautes sont respectivement de 60 et 113 points. Aucune des deux voies ne touche une limite. Les amplitudes crête-à-crête médianes de A0 diffèrent (569 et 446 points) malgré le même volume annoncé. La cause reste indéterminée.
- À −1 cran, A2 atteint 1023 dans quatre fenêtres consécutives (75 à 78 sur 125). Le convertisseur arrive en butée haute. On ne peut pas garantir l’absence d’écrêtage à ce niveau. La montée en volume a été interrompue avant le volume initial.
- La première reprise à −2 crans ressemble au silence sur A0 et A2 (amplitudes crête-à-crête médianes de 86 et 35 points, contre 84 et 33 au silence). On conserve cette capture sans la retenir comme essai du sinus.
- A0 reste entre 81 et 927 sur l’ensemble des captures. Les deux crêtes s’écartent davantage de la moyenne quand on passe de −2 à −1 cran. Aucune saturation du convertisseur observée sur A0. Les extrêmes et moyennes ne permettent pas d’exclure une saturation analogique du microphone ou du préamplificateur avant les limites du convertisseur, ni un pic entre deux lectures.

### Validation officielle de l’étape 3.1

Le 23 décembre 2026, Pierre a confirmé sa décision après les essais physiques avec V0.

> Je valide officiellement l’étape 3.1 avec le volume réduit de deux crans et les réserves documentées.

Le réglage retenu pour la suite est de deux crans sous le volume initial de la mission 2, à distance et gain constants. Les deux prises exploitables à 1 500 Hz à ce niveau laissent au moins 60 points de marge haute sur A2. Les réserves ci-dessus restent applicables, notamment la variabilité des amplitudes et les limites de détection de la saturation analogique. La validation porte sur l’étape 3.1 uniquement.

## 23 décembre 2026 — Mission 3 — Étape 3.2 — Estimation des médiums, V1

**En attente de validation physique par Pierre.**

[Sketch](poc/Snowman_05_TestMediums_V1/Snowman_05_TestMediums_V1.ino) · [Archive Arduino](poc/Snowman_05_TestMediums_V1.zip)

### Principe et limites

V1 reprend la formule du POC 03 fournie par Pierre. Les mesures sur A0, A1 et A2 alternent dans une même fenêtre de 40 ms. On élève les amplitudes crête-à-crête au carré sur 32 bits. Le résidu vaut `max(0L, rawPower - lowPower - highPower)`. Sa racine carrée entière donne l’amplitude estimée. Les filtres RC se chevauchent. Leurs carrés ne forment pas une décomposition exacte de la puissance du signal. Aucun coefficient correctif, seuil de bruit ou lissage.

En appliquant cette formule aux rapports médians des missions 1 et 2, on obtient une part résiduelle indicative de 21 % à 340 Hz, 31 % à 500 Hz, 35 % à 1 000 Hz et 26 % à 1 500 Hz au volume initial. Ces captures séparées permettent de formuler une hypothèse. La mesure à 100 Hz était trop bruitée et la mission 1 ne fournit pas de point à 800 Hz.

Seule la LED verte sur D6 est pilotée. Sa commande PWM vaut la partie entière de 255 × amplitude estimée / 1023. Le traceur à 115200 bauds affiche uniquement l’amplitude brute et l’amplitude estimée. On calcule hors carte la médiane des rapports estimée/brute sur les fenêtres où A0 est non nul. Ce rapport aide à distinguer la réponse relative de la luminosité absolue. V1 ne transmet pas les crêtes absolues utilisées par V0 pour contrôler l’écrêtage.

### Mesures

Pierre a observé un scintillement de la LED verte au silence. La commande PWM calculée est nulle sur 54 fenêtres et non nulle sur 71, avec une médiane de 3 sur 255. À 100 Hz, toute la plage de A0 reste dans celle du silence. Le résidu médian nul ne suffit donc pas à établir une bonne réjection à 100 Hz.

Nano ATmega328P sur COM3, 125 fenêtres par prise. Volume de l’iPhone à −2 crans pour les sinus, distance et gain constants. Les fichiers contiennent les deux valeurs série avec un en-tête ajouté.

| Capture | A0 médiane [min–max] | Médiums médiane [min–max] | Rapport médian | PWM médian /255 | PWM nul /125 |
|---|---:|---:|---:|---:|---:|
| [Silence](poc/Snowman_05_TestMediums_V1-silence.tsv) | 73 [58–140] | 13 [0–70] | 17,4 % | 3 | 54 |
| [100 Hz](poc/Snowman_05_TestMediums_V1-100Hz.tsv) | 77 [68–126] | 0 [0–59] | 0,0 % | 0 | 73 |
| [340 Hz](poc/Snowman_05_TestMediums_V1-340Hz.tsv) | 303 [174–355] | 165 [0–237] | 55,4 % | 41 | 1 |
| [500 Hz](poc/Snowman_05_TestMediums_V1-500Hz.tsv) | 384 [339–441] | 213 [130–269] | 55,4 % | 53 | 0 |
| [800 Hz](poc/Snowman_05_TestMediums_V1-800Hz.tsv) | 455 [399–497] | 246 [112–293] | 54,6 % | 61 | 0 |
| [1 000 Hz](poc/Snowman_05_TestMediums_V1-1000Hz.tsv) | 528 [420–594] | 288 [124–396] | 54,4 % | 71 | 0 |
| [1 500 Hz](poc/Snowman_05_TestMediums_V1-1500Hz.tsv) | 562 [403–642] | 237 [0–348] | 42,2 % | 59 | 2 |

### Bilan de la campagne V1

- À volume constant, la commande médiane de D6 atteint son maximum parmi les essais à 1 000 Hz (71/255). À 1 500 Hz, elle redescend à 59/255 alors que la médiane de A0 augmente de 528 à 562 points. Le rapport médian estimée/brute diminue de 54,4 % à 42,2 %. La réponse reste importante à 1 500 Hz, avec une commande supérieure à celle de 500 Hz (53/255).
- De 340 à 1 000 Hz, le rapport médian se situe entre 54,4 % et 55,4 %. La progression du PWM dans cet intervalle suit surtout le niveau reçu par le microphone. On observe un plateau relatif, sans pic sélectif net.
- Le scintillement au silence et la faiblesse du signal à 100 Hz limitent la conclusion sur les basses. La commande médiane tombe à zéro à 100 Hz, mais 52 fenêtres sur 125 donnent une commande non nulle. Il faudrait une prise à basse fréquence où A0 se distingue du silence pour vérifier la réjection.
- Les fenêtres individuelles varient fortement à 1 000 et 1 500 Hz. Avec trois lectures successives, la cadence par voie diminue par rapport aux missions précédentes. Les crêtes échantillonnées peuvent dépendre de la phase. La cadence effective et cette contribution à la dispersion restent à vérifier.

Les sept captures sont conservées sans correction. Seule l’étape 3.1 est validée. La décision sur V1 reste ouverte.

### Bruit résiduel au silence avec V1

[Capture continue sur COM3, 750 fenêtres de 40 ms](poc/Snowman_05_TestMediums_V1-silence-30s.tsv). Générateur et ventilateurs arrêtés. Pierre n’a remarqué aucune perturbation pendant la capture. Même sketch, même gain et même montage, LED verte pilotée par V1. La capture est découpée en trois blocs consécutifs de 250 fenêtres. Les amplitudes sont en points ADC. P95 et P99 sont les valeurs aux rangs 95 % et 99 % de la série triée, arrondis au rang supérieur.

| Bloc | A0 médiane | Résidu médian | P95 | P99 | Max | PWM non nul | Transitions zéro ↔ positif |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1 | 83 | 19 | 70 | 79 | 83 | 148/250 | 134 |
| 2 | 86 | 22,5 | 66 | 77 | 84 | 157/250 | 137 |
| 3 | 84 | 17 | 57 | 69 | 88 | 145/250 | 152 |
| Ensemble | 84 | 19 | 64 | 77 | 88 | 450/750 | 424 |

Le PWM médian calculé est de 4/255 et le maximum de 21/255. La commande passe 424 fois entre zéro et une valeur positive, y compris les transitions entre blocs. Sur 213 séquences de commande positive, 132 ne durent qu’une fenêtre (environ 40 ms). Ces changements de commande sont cohérents avec le scintillement observé par Pierre. Le port série ne mesure pas directement la luminosité.

Le maximum de 70 points de la première prise de silence (125 fenêtres) est dépassé 22 fois ici. Sur les 750 nouvelles fenêtres, 36 dépassent 64 points et 7 dépassent 77 points. Ces repères décrivent les données recueillies et ne constituent pas une limite garantie.

Dans les captures précédentes à 500, 800 et 1 000 Hz, les 125 fenêtres de chaque fréquence dépassent 88 points. À 340 Hz, 120 sur 125 dépassent ce niveau. Ces essais ne renseignent pas sur les sons utiles de faible amplitude. La correction de V2 reste à discuter.

## 23 décembre 2026 — Mission 3 — Étape 3.2 — Seuil de la LED verte, V2

[Sketch](poc/Snowman_05_TestMediums_V2/Snowman_05_TestMediums_V2.ino) · [Archive Arduino](poc/Snowman_05_TestMediums_V2.zip)

Pierre a retenu le maximum de 88 points relevé pendant les 30 secondes de silence de V1. La seule modification porte sur D6. Jusqu’à 88 points inclus, le PWM vaut zéro. À partir de 89 points, on conserve la conversion de V1, qui donne 22/255 à 89. Aucun lissage ni hystérésis. L’acquisition, le calcul et les deux colonnes série restent identiques. V2 a été compilée et téléversée avec vérification sur le Nano ATmega328P.

### Contrôle au silence

[750 fenêtres de 40 ms sur COM3](poc/Snowman_05_TestMediums_V2-silence-30s.tsv), générateur et ventilateurs arrêtés. Le résidu médian est de 22 points, le 95ᵉ percentile de 46 et le maximum de 67.

| Capture | Fenêtres avec PWM positif selon V1 | Fenêtres avec PWM positif selon V2 |
|---|---:|---:|
| Silence V1 | 450/750 | 0/750 |
| Silence V2 | 575/750 | 0/750 |

Les deux règles ont été appliquées hors carte aux mêmes paires de valeurs pour chaque ligne. Les deux colonnes série ne mesurent pas la luminosité. Pierre confirme que la LED verte est restée éteinte pendant la capture V2.

### Contrôle à 500 Hz

[125 fenêtres à −2 crans](poc/Snowman_05_TestMediums_V2-500Hz.tsv). A0 atteint une médiane de 382 points. Le résidu varie de 108 à 259 points, avec une médiane de 208. Les 125 fenêtres dépassent 88. La commande de D6 est donc identique à celle que V1 aurait produite sur ces valeurs (PWM médian de 51/255). Pierre a observé la LED allumée sans scintillement visible.

### Validation officielle de la correction du scintillement au silence

Le 23 décembre 2026, Pierre a confirmé sa décision après les essais physiques avec V2.

> Je valide officiellement la correction du scintillement au silence apportée par V2.

Avec le seuil de 88 points ADC, la LED verte est restée éteinte pendant les 30 secondes de silence. À 500 Hz et à −2 crans, elle est restée allumée sans scintillement visible.

La validation porte uniquement sur la correction du scintillement au silence dans les conditions testées. La réponse aux sons faibles proches du seuil et le comportement en environnement plus bruyant restent à vérifier. La validation globale de l’étape 3.2 reste en attente.

### Campagne de sélectivité avec V2 — 23 décembre 2026

Nouvelle série au silence puis à six fréquences, avec V2 inchangée sur le Nano. Générateur de l’iPhone à −2 crans, position et gain constants, ventilateurs arrêtés. Après stabilisation, lecture de 125 fenêtres de 40 ms par condition sur COM3. Chaque fichier conserve les deux valeurs série dans l’ordre avec un en-tête ajouté.

Les colonnes A0, résidu et PWM donnent la médiane et les extrêmes. Le rapport est la médiane des quotients résidu/A0 par fenêtre avant application du seuil. Au silence, ce rapport caractérise seulement le bruit. La commande de D6 est recalculée avec la règle de V2. Une fenêtre est active si le résidu dépasse 88. Les transitions comptent les passages entre PWM nul et positif dans chaque capture. La luminosité perçue est à distinguer de cette commande calculée.

| Capture | A0 | Résidu | Rapport | PWM /255 | Actives /125 | Transitions |
|---|---:|---:|---:|---:|---:|---:|
| [Silence](poc/Snowman_05_TestMediums_V2-select-silence.tsv) | 86 [66–102] | 30 [0–59] | 35,8 % | 0 [0–0] | 0 | 0 |
| [100 Hz](poc/Snowman_05_TestMediums_V2-select-100Hz.tsv) | 89 [78–101] | 27 [0–55] | 30,6 % | 0 [0–0] | 0 | 0 |
| [340 Hz](poc/Snowman_05_TestMediums_V2-select-340Hz.tsv) | 273 [156–333] | 140 [48–212] | 51,0 % | 34 [0–52] | 97 | 14 |
| [500 Hz](poc/Snowman_05_TestMediums_V2-select-500Hz.tsv) | 381 [345–418] | 210 [137–257] | 55,3 % | 52 [34–64] | 125 | 0 |
| [800 Hz](poc/Snowman_05_TestMediums_V2-select-800Hz.tsv) | 475 [431–498] | 257 [162–310] | 53,9 % | 64 [40–77] | 125 | 0 |
| [1 000 Hz](poc/Snowman_05_TestMediums_V2-select-1000Hz.tsv) | 497 [376–565] | 269 [50–389] | 53,5 % | 67 [0–96] | 124 | 2 |
| [1 500 Hz · prise instable](poc/Snowman_05_TestMediums_V2-select-1500Hz.tsv) | 286 [58–864] | 108 [0–519] | 40,1 % | 26 [0–129] | 64 | 7 |
| [1 500 Hz · reprise](poc/Snowman_05_TestMediums_V2-select-1500Hz-repeat.tsv) | 509 [356–580] | 217 [0–320] | 43,7 % | 54 [0–79] | 113 | 24 |

#### Observations physiques

- Au silence et à 100 Hz, aucune commande positive. À 100 Hz, toute la plage de A0 (78 à 101) reste dans celle du silence (66 à 102). Le banc ne permet pas de confirmer la sélectivité dans les basses à partir de cette prise.
- À 340 Hz, Pierre a vu un scintillement. La médiane de A0 baisse de 284 à 174 points entre les deuxième et troisième blocs de 25 fenêtres. Dans ce troisième bloc, la commande est nulle sur 13 fenêtres. L’origine de la variation du niveau reçu reste inconnue.
- À 500 et 800 Hz, la commande reste positive pendant toute la capture. Pierre a observé une LED plus lumineuse et stable à 800 Hz par rapport à 500 Hz. À 1 000 Hz, il a perçu une luminosité similaire à 800 Hz et stable malgré une unique fenêtre à zéro.
- À 1 500 Hz, la première prise est conservée à part. Les 50 premières fenêtres ont un niveau brut comparable au silence, puis A0 monte jusqu’à 864. Pour la comparaison, on retient la reprise avec sinus continu confirmé par Pierre. Les médianes de A0 par bloc de 25 fenêtres restent entre 496 et 515 points. Pierre a observé une LED moins lumineuse qu’à 1 000 Hz, avec scintillement.

#### Sélectivité et rôle du seuil

La commande médiane culmine à 1 000 Hz (67/255), près du niveau atteint à 800 Hz (64/255). Entre 1 000 et 1 500 Hz, A0 passe de 497 à 509 points tandis que le rapport médian chute de 53,5 % à 43,7 % et le PWM médian de 67 à 54. Cette baisse en haut de bande est perceptible. Elle reste partielle, car à 1 500 Hz la commande médiane reste proche de celle à 500 Hz (52/255). De 340 à 1 000 Hz, le rapport médian reste entre 51,0 et 55,3 %. Une partie de la hausse de luminosité suit donc le niveau du microphone.

À 340 Hz, les 28 fenêtres de commande nulle ont toutes un résidu compris entre 48 et 88. La règle de V1 aurait donné une commande positive sur chacune. À 1 500 Hz, 9 des 12 fenêtres de commande nulle ont déjà un résidu de zéro avant le seuil. Seules 3 sont coupées par le seuil de 88. Abaisser ce seuil seul ne supprimerait donc pas toutes les extinctions.

La correction du scintillement au silence reste validée. La sélectivité de l’étape 3.2 reste à discuter avec Pierre. V2 est inchangée et aucune V3 n’a été créée.

## 23 décembre 2026 — Contrôle des breadboards du stage de Noël

[Sketch autonome V0](sketches/Snowman_TestBreadboard_V0/Snowman_TestBreadboard_V0.ino) · [ZIP Arduino](sketches/Snowman_TestBreadboard_V0.zip)

**En attente de validation physique par Pierre sur Olaf.** Compilation Nano ATmega328P et essais simulés des commandes réussis. Aucun résultat matériel enregistré pour les huit montages.

Décompresser le ZIP, ouvrir le fichier .ino, sélectionner Arduino Nano ATmega328P et le port de la carte, puis téléverser. Ouvrir le moniteur série à **115200 bauds**. Envoyer un chiffre à la fois, avec ou sans fin de ligne. Une nouvelle commande remplace le test en cours. Envoyer **0** pour tout arrêter et retrouver le menu.

| Chiffre | Contrôle |
|---|---|
| 1 | Rouge D5, vert D6 puis bleu D9, 0,5 s chacun. Retour automatique au menu. |
| 2 | Trois notes ascendantes sur D10, puis retour au menu. |
| 3 | Placer un objet à distance connue. Lire les cm ou le diagnostic d’écho (D2 trigger, D4 echo). |
| 4 | Comparer A0 au silence puis avec le son du téléphone. |
| 5 | Comparer A0, A1 et A1/A0 à 340, 500 et 1 500 Hz. Le rapport devrait diminuer. |
| 6 | Même essai sur A0, A2 et A2/A0. Le rapport devrait augmenter. |
| 7 | D3 facultative, entrée avec rappel interne. HIGH attendu sans pontage, LOW vers GND. Le test du buzzer reste indépendant. |
| 0 | Arrêt, LED et buzzer éteints, retour au menu. |

Les tests 3 à 7 se répètent au maximum deux fois par seconde. Les mesures analogiques utilisent les amplitudes crête-à-crête en points ADC sur 40 ms, sorties éteintes. Un rapport vaut N/D quand A0 est nul. Si A0 reste proche du silence, vérifier le son avant d’interpréter un rapport.

Relever d’abord les résultats sur Olaf. Pour chaque breadboard, conserver la position du téléphone et le volume de référence (−2 crans). Attendre la stabilisation à chaque fréquence et comparer plusieurs lectures avec Olaf. Aucun verdict automatique. Envoyer 0 et couper l’alimentation avant de changer de montage.
