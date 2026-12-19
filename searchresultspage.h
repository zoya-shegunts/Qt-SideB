#ifndef SEARCHRESULTSPAGE_H
#define SEARCHRESULTSPAGE_H

#include <QWidget>

class QGridLayout;
class QScrollArea;
class AlbumCard;
class Album;
class Database;

class SearchResultsPage : public QWidget
{
    Q_OBJECT

public:
    explicit SearchResultsPage(QWidget* parent = nullptr);

    void displayCards(const QList<AlbumCard*>& cards);
    void clearCards();

signals:
    void albumSelected(const Album& album);

private:
    QGridLayout* m_albumsLayout;
    QScrollArea* m_scrollArea;
};

#endif