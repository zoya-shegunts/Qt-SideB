
#include <QApplication>
#include <QDebug>

#include "sideb.h"
#include "database.h"
#include "albumdata.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    Database db;

    if (!db.connectDatabase())
    {
        qDebug() << "Database connection failed!";
        return -1;
    }

    qDebug() << "Database connected successfully!";

    db.createTables();

    if (db.isAlbumsEmpty())
    {
        addInitialAlbums(db);
    }

    const QList<Album> albums = db.getAlbums();

    // for(const Album& album: albums){
    //     db.deleteAlbum(album.id);
    // }

    SideB shop(db);
    shop.show();


    return app.exec();
}
