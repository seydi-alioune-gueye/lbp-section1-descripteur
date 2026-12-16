// Descripteur LBP (Local Binary Pattern) d'une image -> test.txt
// Usage : lbp.exe [image] [sortie]     (par defaut : face.png test.txt)

#include <opencv2/opencv.hpp>

#include <array>
#include <fstream>
#include <iostream>
#include <string>

// Histogramme des 256 motifs LBP d'une image en niveaux de gris.
std::array<int, 256> calculerLBP(const cv::Mat& gris)
{
    // Voisins dans l'ordre en spirale du cours : on part du coin haut-gauche
    // et on tourne dans le sens horaire. Le premier voisin est le bit de poids fort.
    const int dl[8] = { -1, -1, -1,  0,  1,  1,  1,  0 };  // decalage de ligne
    const int dc[8] = { -1,  0,  1,  1,  1,  0, -1, -1 };  // decalage de colonne

    std::array<int, 256> histogramme{};  // initialise a zero

    // Les pixels du contour n'ont pas 8 voisins : on les ignore.
    for (int l = 1; l < gris.rows - 1; ++l)
    {
        for (int c = 1; c < gris.cols - 1; ++c)
        {
            const uchar centre = gris.at<uchar>(l, c);
            int code = 0;

            for (int k = 0; k < 8; ++k)
            {
                const uchar voisin = gris.at<uchar>(l + dl[k], c + dc[k]);
                code = (code << 1) | (voisin > centre ? 1 : 0);
            }

            ++histogramme[code];
        }
    }
    return histogramme;
}

int main(int argc, char** argv)
{
    const std::string entree = argc > 1 ? argv[1] : "face.png";
    const std::string sortie = argc > 2 ? argv[2] : "test.txt";

    const cv::Mat image = cv::imread(entree, cv::IMREAD_COLOR);
    if (image.empty())
    {
        std::cerr << "Impossible de lire l'image : " << entree << '\n';
        return 1;
    }

    cv::Mat gris;
    cv::cvtColor(image, gris, cv::COLOR_BGR2GRAY);

    const std::array<int, 256> histogramme = calculerLBP(gris);

    std::ofstream fichier(sortie);
    if (!fichier)
    {
        std::cerr << "Impossible de creer le fichier : " << sortie << '\n';
        return 1;
    }

    // Une seule ligne : 256 valeurs separees par des tabulations.
    long total = 0;
    for (int i = 0; i < 256; ++i)
    {
        if (i > 0) fichier << '\t';
        fichier << histogramme[i];
        total += histogramme[i];
    }
    fichier << '\n';

    // Controle : total doit valoir (lignes - 2) * (colonnes - 2).
    std::cout << "Image " << gris.cols << " x " << gris.rows
              << ", " << total << " pixels codes -> " << sortie << '\n';
    return 0;
}
