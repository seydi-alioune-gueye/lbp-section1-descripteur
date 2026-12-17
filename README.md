# Section 1 : descripteur de texture LBP

## Consigne

Calculer le descripteur LBP de l'image fournie (C++, OpenCV) et écrire ses
256 valeurs sur une ligne dans `test.txt`, avec un séparateur.

## Principe

1. L'image est convertie en niveaux de gris.
2. Une fenêtre 3x3 parcourt tous les pixels, sauf ceux du contour.
3. Chaque voisin **strictement supérieur** au centre donne `1`, sinon `0`.
4. Les 8 bits sont lus en spirale (sens horaire depuis le coin haut-gauche,
   premier bit de poids fort), ce qui donne un code de 0 à 255.
5. L'histogramme des 256 codes est le descripteur.

Exemple du cours :

```text
54  20  51        1  0  1
36  50  250  ->   0  .  1   ->  10110110 = 182
65  120 48        1  1  0
```

![Calcul du code LBP d'un pixel](images/principe_lbp.png)

## Lancer

```text
LBP.exe [image] [sortie]        (par défaut : face.png test.txt)
```

## Fichiers

| Fichier | Contenu |
|---|---|
| `main.cpp` | Programme C++ |
| `test.txt` | Descripteur obtenu : valeur n° 1 = nombre de codes 0, ..., n° 256 = nombre de codes 255 |
| `verif.py` | Calcul indépendant en Python pour contrôler le résultat (`opencv-python`, `numpy`) |

## Descripteur obtenu

![Histogramme des 256 codes](images/histogramme.png)

## Vérification

Pour l'image de 178 x 218 pixels, la somme des 256 valeurs vaut
176 x 216 = **38 016**, soit un code par pixel intérieur. `verif.py` donne un
descripteur identique :

```text
python verif.py face.png test.txt
```

## Environnement

- Windows 11, Visual Studio Community 2026 (C++), OpenCV 4.14.0
- Intel Core Ultra 7 256V, 16 Go de RAM

## Compiler un programme

1. Créer un projet « Application console » C++ et remplacer son code par le
   `main.cpp` de la section voulue.
2. Dans les propriétés du projet (plateforme x64), en supposant OpenCV extrait dans `C:\opencv` :

| Réglage | Valeur |
|---|---|
| C/C++ → Général → Autres répertoires Include | `C:\opencv\build\include` |
| Éditeur de liens → Général → Répertoires de bibliothèques | `C:\opencv\build\x64\vc16\lib` |
| Éditeur de liens → Entrée → Dépendances (Debug) | `opencv_world4140d.lib` |
| Éditeur de liens → Entrée → Dépendances (Release) | `opencv_world4140.lib` |
| Débogage → Environnement | `PATH=C:\opencv\build\x64\vc16\bin;%PATH%` |

3. Lancer avec `Ctrl+F5`.

## Données

L'image de visage fournie sur la page du cours n'est pas incluse. L'enregistrer sous `face.png` dans le dossier du projet.

## Autres sections

- [lbp-section2-classification](https://github.com/seydi-alioune-gueye/lbp-section2-classification)
- [lbp-section3-metriques](https://github.com/seydi-alioune-gueye/lbp-section3-metriques)
- [Section 4](https://github.com/seydi-alioune-gueye/lbp-section4-multiechelle)
- [Section 5](https://github.com/seydi-alioune-gueye/lbp-section5-augmentation)
- [Section 6](https://github.com/seydi-alioune-gueye/lbp-section6-multivues)
- [Deep learning (Keras)](https://github.com/seydi-alioune-gueye/lbp-section8-deeplearning)
