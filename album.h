#ifndef ALBUM_H
#define ALBUM_H

#include <QString>

struct Album
{
    int id;
    QString name;
    QString artist;
    QString genre;
    double priceUSD;
    double priceAMD;
    QString imagePath;
    int quantity;

    QString inclusion;
    QString tracklist;
    QString productDetails;
};

#endif // ALBUM_H
