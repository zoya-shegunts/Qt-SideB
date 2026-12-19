#include "database.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

Database::Database()
{}

bool Database::connectDatabase()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");

    m_db.setDatabaseName("sideb.db");

    if (!m_db.open())
    {
        qDebug() << "Database connection failed:"
                 << m_db.lastError().text();

        return false;
    }

    qDebug() << "Database connected successfully!";

    QSqlQuery query(m_db);
    query.exec("PRAGMA foreign_keys = ON");

    return true;
}

void Database::closeDatabase()
{
    m_db.close();
}

void Database::createTables()
{
    QSqlQuery query(m_db);

    QString createAlbumsTable = R"(
        CREATE TABLE IF NOT EXISTS Albums (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            artist TEXT NOT NULL,
            genre TEXT,
            priceUSD REAL,
            priceAMD REAL,
            imagePath TEXT,
            quantity INTEGER DEFAULT 1,

            inclusion TEXT,
            tracklist TEXT,
            productDetails TEXT
        )
    )";

    QString createFavoritesTable = R"(
    CREATE TABLE IF NOT EXISTS Favorites (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        album_id INTEGER UNIQUE,
        FOREIGN KEY (album_id) REFERENCES Albums(id)
    )
    )";

    if (!query.exec(createAlbumsTable))
    {
        qDebug() << "Albums table creation failed:"
                 << query.lastError().text();
        return;
    }

    qDebug() << "Albums table created successfully!";

    if (!query.exec(createFavoritesTable))
    {
        qDebug() << "Favorites table creation failed:"
                 << query.lastError().text();
        return;
    }

    qDebug() << "Favorites table created successfully!";
}

bool Database::addAlbum(const QString &name,
                        const QString &artist,
                        const QString &genre,
                        double priceUSD,
                        double priceAMD,
                        const QString &imagePath,
                        int quantity,
                        const QString &inclusion,
                        const QString &tracklist,
                        const QString &productDetails)
{
    QSqlQuery query(m_db);

    query.prepare(
        "INSERT INTO Albums (name, artist, genre, priceUSD, priceAMD, imagePath, quantity, inclusion, tracklist, productDetails) "
        "VALUES (:name, :artist, :genre, :priceUSD, :priceAMD, :imagePath, :quantity, :inclusion, :tracklist, :productDetails)"
        );

    query.bindValue(":name", name);
    query.bindValue(":artist", artist);
    query.bindValue(":genre", genre);
    query.bindValue(":priceUSD", priceUSD);
    query.bindValue(":priceAMD", priceAMD);
    query.bindValue(":imagePath", imagePath);
    query.bindValue(":quantity", quantity);
    query.bindValue(":inclusion", inclusion);
    query.bindValue(":tracklist", tracklist);
    query.bindValue(":productDetails", productDetails);

    if (!query.exec())
    {
        qDebug() << "Album insertion failed:"
                 << query.lastError().text();

        return false;
    }

    qDebug() << "Album added successfully!";

    return true;
}

QList<Album> Database::getAlbums()
{
    QList<Album> albums;

    QSqlQuery query(m_db);

    if (!query.exec("SELECT * FROM Albums"))
    {
        qDebug() << "Failed to retrieve albums:"
                 << query.lastError().text();

        return albums;
    }

    while (query.next())
    {
        Album album;

        album.id = query.value("id").toInt();
        album.name = query.value("name").toString();
        album.artist = query.value("artist").toString();
        album.genre = query.value("genre").toString();
        album.priceUSD = query.value("priceUSD").toDouble();
        album.priceAMD = query.value("priceAMD").toDouble();
        album.imagePath = query.value("imagePath").toString();
        album.quantity = query.value("quantity").toInt();
        album.inclusion = query.value("inclusion").toString();
        album.tracklist = query.value("tracklist").toString();
        album.productDetails = query.value("productDetails").toString();

        albums.append(album);
    }

    return albums;
}

bool Database::deleteAlbum(int id)
{
    QSqlQuery query(m_db);

    query.prepare("DELETE FROM Albums WHERE id = :id");

    query.bindValue(":id", id);

    if (!query.exec())
    {
        qDebug() << "Failed to delete album:"
                 << query.lastError().text();

        return false;
    }

    qDebug() << "Album deleted successfully!";

    return true;
}

bool Database::isAlbumsEmpty()
{
    QSqlQuery query(m_db);

    query.exec("SELECT COUNT(*) FROM Albums");

    if (query.next())
    {
        return query.value(0).toInt() == 0;
    }

    return false;
}

bool Database::addFavorite(int albumID)
{
    QSqlQuery query(m_db);

    query.prepare(
        "INSERT INTO Favorites (album_id) VALUES (?)"
        );

    query.addBindValue(albumID);

    if (!query.exec()) {
        qDebug() << "Could not add favorite:"
                 << query.lastError().text();
        return false;
    }

    return true;
}

bool Database::removeFavorite(int albumID)
{
    QSqlQuery query(m_db);

    query.prepare("DELETE FROM Favorites WHERE album_id = ?");
    query.addBindValue(albumID);

    if (!query.exec())
    {
        qDebug() << "Could not remove favorite:"
                 << query.lastError().text();
        return false;
    }

    return true;
}

QList<Album> Database::getFavorites()
{
    QList<Album> favorites;

    QSqlQuery query(m_db);

    query.exec(R"(
        SELECT Albums.*
        FROM Albums
        INNER JOIN Favorites
        ON Albums.id = Favorites.album_id
    )");

    while (query.next()) {
        Album album;

        album.id = query.value("id").toInt();
        album.name = query.value("name").toString();
        album.artist = query.value("artist").toString();
        album.genre = query.value("genre").toString();
        album.priceUSD = query.value("priceUSD").toDouble();
        album.priceAMD = query.value("priceAMD").toDouble();
        album.imagePath = query.value("imagePath").toString();
        album.quantity = query.value("quantity").toInt();
        album.inclusion = query.value("inclusion").toString();
        album.tracklist = query.value("tracklist").toString();
        album.productDetails = query.value("productDetails").toString();

        favorites.append(album);
    }

    return favorites;
}

void Database::clearFavorites()
{
    QSqlQuery query(m_db);

    if (!query.exec("DELETE FROM Favorites")) {
        qDebug() << "Could not clear favorites:"
                 << query.lastError().text();
    }
}

bool Database::isFavorite(int albumID)
{
    QSqlQuery query(m_db);

    query.prepare("SELECT 1 FROM Favorites WHERE album_id = ?");
    query.addBindValue(albumID);

    if (!query.exec()) {
        qDebug() << "Could not check favorite:" << query.lastError().text();
        return false;
    }

    return query.next();
}