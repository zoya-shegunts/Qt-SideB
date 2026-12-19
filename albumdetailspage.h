#ifndef ALBUMDETAILSPAGE_H
#define ALBUMDETAILSPAGE_H

#include <QWidget>
#include "album.h"

class QLabel;
class QToolButton;
class QTextEdit;
class QSpinBox;
class SQtring;
class Database;

class AlbumDetailsPage : public QWidget
{
    Q_OBJECT
public:
    AlbumDetailsPage(const Album& selectedAlbum, Database& db, QWidget* parent = nullptr);
    void changeFavoriteButtonText(const SQtring text);
    void changeCurrency(const QString& currency);

signals:
    void albumHearted(const Album& album);
    void albumUnhearted(const Album& album);

private:
    void playHeartBurst();

private:
    Album m_selectedAlbum;

    QLabel* m_cover;
    QLabel* m_artistalbum;
    QLabel* m_priceAMD;
    QLabel* m_priceUSD;
    QToolButton* m_favorites;

    QTextEdit* m_inclusion;
    QTextEdit* m_tracklist;
    QTextEdit* m_productDetails;

    bool isFavorite;
    Database& m_db;
};

#endif // ALBUMDETAILSPAGE_H
