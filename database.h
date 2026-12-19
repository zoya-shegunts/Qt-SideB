#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QList>
#include "album.h"

class Database
{
public:
    Database();

    bool connectDatabase();
    void closeDatabase();

    void createTables();
    bool addAlbum(const QString &name,
                  const QString &artist,
                  const QString &genre,
                  double priceUSD,
                  double priceAMD,
                  const QString &imagePath,
                  int quantity,
                  const QString &inclusion,
                  const QString &tracklist,
                  const QString &productDetails);
    QList<Album> getAlbums();
    bool deleteAlbum(int id);
    bool isAlbumsEmpty();

    bool addFavorite(int albumID);
    bool removeFavorite(int albumID);
    QList<Album> getFavorites();
    void clearFavorites();
    bool isFavorite(int albumID);

private:
    QSqlDatabase m_db;
};

#endif // DATABASE_H
