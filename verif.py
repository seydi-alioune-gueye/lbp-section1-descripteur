# Controle independant du programme C++.
# Usage : py verif.py face.png test.txt
import sys

import cv2
import numpy as np


def lbp(gris):
    g = gris.astype(np.int16)
    centre = g[1:-1, 1:-1]
    h, l = g.shape
    # Ordre en spirale du cours : haut-gauche puis sens horaire.
    voisins = [(-1, -1), (-1, 0), (-1, 1), (0, 1), (1, 1), (1, 0), (1, -1), (0, -1)]
    code = np.zeros_like(centre)
    for dl, dc in voisins:
        code = code * 2 + (g[1 + dl:h - 1 + dl, 1 + dc:l - 1 + dc] > centre)
    return np.bincount(code.ravel(), minlength=256)


if __name__ == "__main__":
    exemple = np.array([[54, 20, 51], [36, 50, 250], [65, 120, 48]], np.uint8)
    assert np.flatnonzero(lbp(exemple)).tolist() == [182], "exemple du cours"
    print("Exemple du cours : 182, correct")

    if len(sys.argv) == 3:
        image = cv2.imread(sys.argv[1], cv2.IMREAD_COLOR)
        if image is None:
            sys.exit("Image illisible : " + sys.argv[1])
        attendu = lbp(cv2.cvtColor(image, cv2.COLOR_BGR2GRAY))
        obtenu = np.loadtxt(sys.argv[2], dtype=int)
        print("Identique" if np.array_equal(attendu, obtenu) else "Different")
