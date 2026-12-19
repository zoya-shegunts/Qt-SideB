#ifndef SIDEB_H
#define SIDEB_H

#include <QWidget>

class QLabel;
class QLineEdit;
class QPushButton;
class QComboBox;
class QScrollArea;
class QStackedWidget;
class QToolButton;
class FavoritePage;
class Database;
class AlbumCard;
class SearchResultsPage;
class QGridLayout;
class QMovie;
class SettingsWindow;

class SideB : public QWidget
{
    Q_OBJECT
public:
    SideB(Database& db, QWidget* parent = nullptr);

private:
    void showFavorites();
    void hideFavorites();
    void searchAlbums(const QString& text);
    void displayAlbums(const QList<AlbumCard*>& cards, QGridLayout* layout);

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    QLabel* m_logo;
    QPushButton *m_about_sideb, *m_settings, *m_favorites;
    QToolButton* m_back;
    QComboBox* m_currency;

    QLineEdit* m_albumName;
    QPushButton* m_search;


    QStackedWidget *m_pages;
    QWidget *m_explorePage;
    QScrollArea* m_scrollArea;
    FavoritePage* m_favoritePage;
    QList<AlbumCard*> m_albumcards;
    QList<AlbumCard*> m_favalbumcards;
    SearchResultsPage* m_searchResultsPage;
    QGridLayout* m_albumsLayout;
    SettingsWindow* m_settingsWindow;

    QLabel* m_intro;
    QMovie* m_movie;

    Database& m_db;
    void create();
    void layout();
    void connect();

};

#endif // SIDEB_H
