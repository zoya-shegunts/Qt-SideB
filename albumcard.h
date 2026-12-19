#ifndef ALBUMCARD_H
#define ALBUMCARD_H
#include <QWidget>
#include <QMouseEvent>
#include "album.h"
#include "database.h"

class QLabel;
class QToolButton;
class QCheckBox;

class AlbumCard : public QWidget
{
    Q_OBJECT
public:
    AlbumCard(const Album& album, Database& db,
              bool favoritePageCard = false, QWidget* p = nullptr);
    void mousePressEvent(QMouseEvent* event) override;

    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void changeCurrency(const QString& currency);

    void setFavorite(bool favorite);
    const Album& getAlbum() const { return m_album; }
    bool isSelected() const;

signals:
    void albumClicked(const Album& album);
    void albumHearted(const Album& album);
    void albumUnhearted(const Album& album);
    void selectionChanged(bool checked);

private:
    QLabel* m_albumName;
    QLabel* m_artistName;
    QLabel* m_genre;
    QLabel* m_priceUSD;
    QLabel* m_priceAMD;
    QLabel* m_cover;
    QToolButton* m_favorites;
    QCheckBox* m_checked;
    bool isFavorite = false;
    bool m_favoritePageCard;
    int m_count = 0;

    Album m_album;
    Database& m_db;
};

#endif // ALBUMCARD_H
